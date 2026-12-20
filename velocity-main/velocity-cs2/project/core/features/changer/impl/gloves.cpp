#include <pch/pch.hpp>
#include <utilities/memory/memory.hpp>
#include <utilities/addresses/addresses.hpp>
#include <core/systems/systems.hpp>
#include <core/features/features.hpp>
#include <core/settings.hpp>
#include <protection/game_addresses.hpp>

namespace features::changer {

	namespace {

		constexpr std::uint16_t k_default_t_gloves{ 5028 };
		constexpr std::uint16_t k_default_ct_gloves{ 5029 };

		struct glove_state
		{
			std::uintptr_t pawn{};
			std::uint16_t def_index{};
			int paint_kit{};
			int seed{};
			float wear{};
			float spawn_time{};
			std::uint8_t team{};
			bool valid{};

			bool operator==( const glove_state& ) const = default;
		};

		glove_state g_last{};

		std::uint16_t default_gloves_for_team( std::uint8_t team )
		{
			if ( team == 2 )
			{
				return k_default_t_gloves;
			}

			if ( team == 3 )
			{
				return k_default_ct_gloves;
			}

			return 0;
		}

		void apply_gloves( std::uintptr_t pawn, std::uint16_t def_index, int paint_kit, int seed, float wear )
		{
			if ( !pawn || !def_index )
			{
				return;
			}

			const auto iv = pawn + SCHEMA( "C_CSPlayerPawn", "m_EconGloves"_hash );
			if ( !iv )
			{
				return;
			}

			detail::remove_attributes( iv );
			memory::write<bool>( iv + SCHEMA( "C_EconItemView", "m_bInitialized"_hash ), false );
			memory::write<std::uint16_t>( iv + SCHEMA( "C_EconItemView", "m_iItemDefinitionIndex"_hash ), def_index );
			memory::write<bool>( iv + SCHEMA( "C_EconItemView", "m_bDisallowSOC"_hash ), false );
			memory::write<bool>( iv + SCHEMA( "C_EconItemView", "m_bRestoreCustomMaterialAfterPrecache"_hash ), true );

			const auto is_default = def_index == k_default_t_gloves || def_index == k_default_ct_gloves;
			memory::write<std::uint32_t>( iv + SCHEMA( "C_EconItemView", "m_iItemIDHigh"_hash ), is_default ? 0u : 0xFFFFFFFFu );

			if ( paint_kit > 0 )
			{
				memory::write<int>( iv + SCHEMA( "C_EconItemView", "m_iEntityQuality"_hash ), 3 );
				detail::create_attributes( iv, paint_kit, wear, seed, -1 );
			}

			const auto create_pk = PATTERN (patterns::glove_create_paint_kit);
			const auto body_group_site = PATTERN (patterns::glove_set_body_group);
			const auto set_body_group = body_group_site
				? body_group_site + 5 + memory::read<std::int32_t>( body_group_site + 1 )
				: 0;

			__try
			{
				if ( create_pk && paint_kit > 0 )
				{
					const auto generated = memory::call<std::uintptr_t>( create_pk, iv );
					if ( generated )
					{
						if ( const auto info = g_econ_item_system.find_paint_kit( paint_kit ) )
						{
							memory::write<const char*>( generated + 8, info->name.c_str( ) );
						}
					}
				}

				if ( set_body_group )
				{
					memory::call<void>( set_body_group, pawn, xs( "first_or_third_person" ), 1u );
				}
			}
			__except ( EXCEPTION_EXECUTE_HANDLER )
			{
			}

			memory::write<bool>( iv + SCHEMA( "C_EconItemView", "m_bInitialized"_hash ), true );
			memory::write<bool>( pawn + SCHEMA( "C_CSPlayerPawn", "m_bNeedToReApplyGloves"_hash ), true );
		}

	} // namespace

	void gloves::on_frame_stage_notify( )
	{
		const auto local = systems::g_local.get( );
		if ( !local.is_alive || systems::g_local.is_in_cinematic( ) || !local.pawn )
		{
			return;
		}

		const auto pawn = local.pawn;
		const auto team = memory::read<std::uint8_t>( pawn + SCHEMA( "C_BaseEntity", "m_iTeamNum"_hash ) );
		const auto spawn_time = memory::read<float>( pawn + SCHEMA( "C_CSPlayerPawnBase", "m_flLastSpawnTimeIndex"_hash ) );

		const econ_item_system::item_def* selected_def{ nullptr };
		const settings::changer::applied_skin* selected_skin{ nullptr };

		for ( const auto& [ def_idx, skin ] : settings::g_changer.skins.data )
		{
			const auto def = g_econ_item_system.find_def( def_idx );
			if ( !def || def->category != econ_item_system::item_category::glove )
			{
				continue;
			}

			selected_def = def;
			selected_skin = &skin;
			break;
		}

		std::uint16_t target_def{};
		int paint_kit{};
		int seed{};
		float wear{ 0.0001f };

		if ( selected_def && selected_skin && selected_skin->paint_kit_id > 0 )
		{
			target_def = static_cast< std::uint16_t >( selected_def->def_index );
			paint_kit = selected_skin->paint_kit_id;
			seed = std::clamp( selected_skin->seed, 0, 1000 );
			wear = std::clamp( selected_skin->wear, 0.0001f, 1.0f );
		}
		else
		{
			target_def = default_gloves_for_team( team );
			if ( !target_def )
			{
				return;
			}

			if ( g_last.valid && !( g_last.pawn == pawn && g_last.def_index == target_def && g_last.spawn_time == spawn_time ) )
			{
				apply_gloves( pawn, target_def, 0, 0, 0.0f );
				g_last = glove_state{ pawn, target_def, 0, 0, 0.0f, spawn_time, team, true };
			}
			return;
		}

		const glove_state desired{ pawn, target_def, paint_kit, seed, wear, spawn_time, team, true };
		if ( g_last.valid && g_last == desired )
		{
			return;
		}

		apply_gloves( pawn, target_def, paint_kit, seed, wear );
		g_last = desired;
	}

} // namespace features::changer