#include <pch/pch.hpp>
#include <utilities/memory/memory.hpp>
#include <utilities/addresses/addresses.hpp>
#include <core/systems/systems.hpp>
#include <core/features/features.hpp>
#include <core/settings.hpp>
#include <protection/game_addresses.hpp>
namespace features::changer {

	namespace detail {

		inline static std::uint32_t murmurhash2_lower( const char* str, int len, std::uint32_t seed )
		{
			constexpr auto m{ 0x5bd1e995 };
			constexpr auto r{ 24 };

			auto h = seed ^ len;
			auto i{ 0 };

			while ( len >= 4 )
			{
				auto k =
					static_cast< std::uint32_t >( ( str[ i ] >= 'A' && str[ i ] <= 'Z' ) ? str[ i ] + 32 : str[ i ] ) |
					( static_cast< std::uint32_t >( ( str[ i + 1 ] >= 'A' && str[ i + 1 ] <= 'Z' ) ? str[ i + 1 ] + 32 : str[ i + 1 ] ) << 8 ) |
					( static_cast< std::uint32_t >( ( str[ i + 2 ] >= 'A' && str[ i + 2 ] <= 'Z' ) ? str[ i + 2 ] + 32 : str[ i + 2 ] ) << 16 ) |
					( static_cast< std::uint32_t >( ( str[ i + 3 ] >= 'A' && str[ i + 3 ] <= 'Z' ) ? str[ i + 3 ] + 32 : str[ i + 3 ] ) << 24 );

				k *= m;
				k ^= k >> r;
				k *= m;

				h *= m;
				h ^= k;

				i += 4;
				len -= 4;
			}

			switch ( len )
			{
			case 3: h ^= static_cast< std::uint32_t >( ( str[ i + 2 ] >= 'A' && str[ i + 2 ] <= 'Z' ) ? str[ i + 2 ] + 32 : str[ i + 2 ] ) << 16; [[fallthrough]];
			case 2: h ^= static_cast< std::uint32_t >( ( str[ i + 1 ] >= 'A' && str[ i + 1 ] <= 'Z' ) ? str[ i + 1 ] + 32 : str[ i + 1 ] ) << 8; [[fallthrough]];
			case 1: h ^= static_cast< std::uint32_t >( ( str[ i ] >= 'A' && str[ i ] <= 'Z' ) ? str[ i ] + 32 : str[ i ] ); h *= m;
			}

			h ^= h >> 13;
			h *= m;
			h ^= h >> 15;

			return h;
		}

		inline static std::uint32_t make_subclass_token( std::int16_t def_index )
		{
			const auto s = std::to_string( def_index );
			return murmurhash2_lower( s.c_str( ), static_cast< int >( s.length( ) ), 0x31415926 );
		}

		inline static std::uint32_t knife_subclass_id( std::int16_t definition_index )
		{
			switch ( definition_index )
			{
			case 500: return 3933374535u;
			case 503: return 3787235507u;
			case 505: return 4046390180u;
			case 506: return 2047704618u;
			case 507: return 1731408398u;
			case 508: return 1638561588u;
			case 509: return 2282479884u;
			case 512: return 3412259219u;
			case 514: return 2511498851u;
			case 515: return 1353709123u;
			case 516: return 4269888884u;
			case 517: return 1105782941u;
			case 518: return 275962944u;
			case 519: return 1338637359u;
			case 520: return 3230445913u;
			case 521: return 3206681373u;
			case 522: return 2595277776u;
			case 523: return 4029975521u;
			case 525: return 365028728u;
			case 526: return 3845286452u;
			default: return 0;
			}
		}

	} // namespace detail

	void knives::on_frame_stage_notify( )
	{
		this->process_hud_clear( );

		const auto local = systems::g_local.get( );
		if ( !local.is_alive || systems::g_local.is_in_cinematic( ) || !local.pawn || !local.controller )
		{
			return;
		}

		const auto weapon_services = memory::read<std::uintptr_t>( local.pawn + SCHEMA( "C_BasePlayerPawn", "m_pWeaponServices"_hash ) );
		if ( !weapon_services )
		{
			return;
		}

		const settings::changer::applied_skin* selected_skin{ nullptr };
		const econ_item_system::item_def* selected_knife_def{ nullptr };

		for ( const auto& [def_idx, skin] : settings::g_changer.skins.data )
		{
			const auto def = g_econ_item_system.find_def( def_idx );
			if ( !def || def->category != econ_item_system::item_category::knife )
			{
				continue;
			}

			selected_skin = &skin;
			selected_knife_def = def;
			break;
		}

		const auto weapons_base = weapon_services + SCHEMA( "CPlayer_WeaponServices", "m_hMyWeapons"_hash );
		const auto weapons_size = memory::read<int>( weapons_base );
		const auto weapons_data = memory::read<std::uintptr_t>( weapons_base + 0x8 );

		if ( !weapons_data || weapons_size <= 0 )
		{
			return;
		}

		const auto active_handle = memory::read<std::uint32_t>( weapon_services + SCHEMA( "CPlayer_WeaponServices", "m_hActiveWeapon"_hash ) );
		const auto active_weapon = systems::g_entities.lookup( active_handle );

		if ( this->m_tracked_pawn != local.pawn )
		{
			this->m_original = {};
			this->m_overridden = false;
			this->m_last_active_handle = 0;
			this->m_tracked_pawn = local.pawn;
		}

		for ( auto i = 0; i < weapons_size; ++i )
		{
			const auto handle = memory::read<std::uint32_t>( weapons_data + i * sizeof( std::uint32_t ) );
			const auto weapon = systems::g_entities.lookup( handle );

			if ( !weapon )
			{
				continue;
			}

			const auto iv = weapon + SCHEMA( "C_EconEntity", "m_AttributeManager"_hash ) + SCHEMA( "C_AttributeContainer", "m_Item"_hash );
			const auto current_def_index = memory::read<std::uint16_t>( iv + SCHEMA( "C_EconItemView", "m_iItemDefinitionIndex"_hash ) );
			const auto current_def = g_econ_item_system.find_def( static_cast< std::int16_t >( current_def_index ) );

			if ( !current_def || current_def->category != econ_item_system::item_category::knife )
			{
				continue;
			}

			if ( !selected_knife_def )
			{
				this->restore( weapon, iv, active_weapon, local.pawn );
				break;
			}

			if ( !this->m_overridden )
			{
				this->capture_original( weapon, iv );
			}

			auto target_token = detail::knife_subclass_id( selected_knife_def->def_index );
			if ( !target_token )
			{
				target_token = detail::make_subclass_token( selected_knife_def->def_index );
			}
			const auto current_subclass = memory::read<std::uint32_t>( weapon + SCHEMA( "C_BaseEntity", "m_nSubclassID"_hash ) );
			const auto current_pk = memory::read<int>( weapon + SCHEMA( "C_EconEntity", "m_nFallbackPaintKit"_hash ) );

			if ( current_subclass == target_token && current_pk == selected_skin->paint_kit_id )
			{
				break;
			}

			const auto steam_id = memory::read<std::uintptr_t>( local.controller + SCHEMA( "CBasePlayerController", "m_steamID"_hash ) );
			const auto account_id = static_cast< std::uint32_t >( steam_id & 0xffffffff );

			this->apply( weapon, iv, selected_knife_def, selected_skin, account_id, active_weapon, local.pawn );
			break;
		}

		if ( active_handle != this->m_last_active_handle )
		{
			this->m_last_active_handle = active_handle;

			if ( this->m_overridden && active_weapon )
			{
				const auto iv = active_weapon + SCHEMA( "C_EconEntity", "m_AttributeManager"_hash ) + SCHEMA( "C_AttributeContainer", "m_Item"_hash );
				const auto def_index = memory::read<std::uint16_t>( iv + SCHEMA( "C_EconItemView", "m_iItemDefinitionIndex"_hash ) );
				const auto def = g_econ_item_system.find_def( static_cast< std::int16_t >( def_index ) );

				if ( def && def->category == econ_item_system::item_category::knife )
				{
					const auto paint_kit_id = memory::read<int>( active_weapon + SCHEMA( "C_EconEntity", "m_nFallbackPaintKit"_hash ) );
					const auto pk = g_econ_item_system.find_paint_kit( paint_kit_id );
					this->update_view_model( local.pawn, iv, pk );
				}
			}
		}
	}

	void knives::capture_original( std::uintptr_t weapon, std::uintptr_t iv )
	{
		if ( this->m_original.captured )
		{
			return;
		}

		this->m_original.def_index = memory::read<std::uint16_t>( iv + SCHEMA( "C_EconItemView", "m_iItemDefinitionIndex"_hash ) );
		this->m_original.id_high = memory::read<std::uint32_t>( iv + SCHEMA( "C_EconItemView", "m_iItemIDHigh"_hash ) );
		this->m_original.id_low = memory::read<std::uint32_t>( iv + SCHEMA( "C_EconItemView", "m_iItemIDLow"_hash ) );
		this->m_original.account_id = memory::read<std::uint32_t>( iv + SCHEMA( "C_EconItemView", "m_iAccountID"_hash ) );
		this->m_original.initialized = memory::read<bool>( iv + SCHEMA( "C_EconItemView", "m_bInitialized"_hash ) );
		this->m_original.paint_kit = memory::read<int>( weapon + SCHEMA( "C_EconEntity", "m_nFallbackPaintKit"_hash ) );
		this->m_original.seed = memory::read<int>( weapon + SCHEMA( "C_EconEntity", "m_nFallbackSeed"_hash ) );
		this->m_original.wear = memory::read<float>( weapon + SCHEMA( "C_EconEntity", "m_flFallbackWear"_hash ) );
		this->m_original.stattrak = memory::read<int>( weapon + SCHEMA( "C_EconEntity", "m_nFallbackStatTrak"_hash ) );
		this->m_original.captured = true;
	}

	void knives::apply( std::uintptr_t weapon, std::uintptr_t iv, const econ_item_system::item_def* def, const settings::changer::applied_skin* skin, std::uint32_t account_id, std::uintptr_t active_weapon, std::uintptr_t pawn )
	{
		this->m_pending_hud_iv = 0;
		this->m_pending_hud_weapon = 0;

		memory::write<std::uint16_t>( iv + SCHEMA( "C_EconItemView", "m_iItemDefinitionIndex"_hash ), static_cast< std::uint16_t >( def->def_index ) );
		memory::write<std::uint32_t>( iv + SCHEMA( "C_EconItemView", "m_iItemIDHigh"_hash ), 0xFFFFFFFF );
		memory::write<std::uint32_t>( iv + SCHEMA( "C_EconItemView", "m_iItemIDLow"_hash ), 0x10 );
		memory::write<std::uint32_t>( iv + SCHEMA( "C_EconItemView", "m_iAccountID"_hash ), account_id );
		memory::write<bool>( iv + SCHEMA( "C_EconItemView", "m_bInitialized"_hash ), true );
		memory::write<bool>( iv + SCHEMA( "C_EconItemView", "m_bDisallowSOC"_hash ), false );
		memory::write<bool>( iv + SCHEMA( "C_EconItemView", "m_bRestoreCustomMaterialAfterPrecache"_hash ), true );

		memory::write<int>( weapon + SCHEMA( "C_EconEntity", "m_nFallbackPaintKit"_hash ), skin->paint_kit_id );
		memory::write<int>( weapon + SCHEMA( "C_EconEntity", "m_nFallbackSeed"_hash ), skin->seed );
		memory::write<float>( weapon + SCHEMA( "C_EconEntity", "m_flFallbackWear"_hash ), skin->wear );
		memory::write<int>( weapon + SCHEMA( "C_EconEntity", "m_nFallbackStatTrak"_hash ), skin->stattrak ? 0 : -1 );
		memory::write<int>( iv + SCHEMA( "C_EconItemView", "m_iEntityQuality"_hash ), skin->stattrak ? 9 : 3 );

		detail::remove_attributes( iv );
		detail::create_attributes( iv, skin->paint_kit_id, skin->wear, skin->seed, skin->stattrak ? 0 : -1 );

		const auto pk = g_econ_item_system.find_paint_kit( skin->paint_kit_id );

		this->update_model( weapon, iv, static_cast< std::uint16_t >( def->def_index ) );
		this->rebuild_paint( weapon, iv, pawn, pk );
		this->schedule_hud_clear( iv, weapon );

		this->m_overridden = true;
	}

	void knives::restore( std::uintptr_t weapon, std::uintptr_t iv, std::uintptr_t active_weapon, std::uintptr_t pawn )
	{
		if ( !this->m_overridden || !this->m_original.captured )
		{
			return;
		}

		this->m_pending_hud_iv = 0;
		this->m_pending_hud_weapon = 0;

		memory::write<std::uint16_t>( iv + SCHEMA( "C_EconItemView", "m_iItemDefinitionIndex"_hash ), this->m_original.def_index );
		memory::write<std::uint32_t>( iv + SCHEMA( "C_EconItemView", "m_iItemIDHigh"_hash ), this->m_original.id_high );
		memory::write<std::uint32_t>( iv + SCHEMA( "C_EconItemView", "m_iItemIDLow"_hash ), this->m_original.id_low );
		memory::write<std::uint32_t>( iv + SCHEMA( "C_EconItemView", "m_iAccountID"_hash ), this->m_original.account_id );
		memory::write<bool>( iv + SCHEMA( "C_EconItemView", "m_bInitialized"_hash ), this->m_original.initialized );

		memory::write<int>( weapon + SCHEMA( "C_EconEntity", "m_nFallbackPaintKit"_hash ), this->m_original.paint_kit );
		memory::write<int>( weapon + SCHEMA( "C_EconEntity", "m_nFallbackSeed"_hash ), this->m_original.seed );
		memory::write<float>( weapon + SCHEMA( "C_EconEntity", "m_flFallbackWear"_hash ), this->m_original.wear );
		memory::write<int>( weapon + SCHEMA( "C_EconEntity", "m_nFallbackStatTrak"_hash ), this->m_original.stattrak );

		const auto pk = g_econ_item_system.find_paint_kit( this->m_original.paint_kit );

		this->update_model( weapon, iv, this->m_original.def_index );
		this->rebuild_paint( weapon, iv, pawn, pk );
		this->schedule_hud_clear( iv, weapon );

		this->m_overridden = false;
	}

	void knives::update_model( std::uintptr_t weapon, std::uintptr_t iv, std::uint16_t def_index )
	{
		auto subclass_id = detail::knife_subclass_id( static_cast< std::int16_t >( def_index ) );
		if ( !subclass_id )
		{
			subclass_id = detail::make_subclass_token( static_cast< std::int16_t >( def_index ) );
		}

		memory::write<std::uint32_t>( weapon + SCHEMA( "C_BaseEntity", "m_nSubclassID"_hash ), subclass_id );

		const auto update_subclass = PATTERN( patterns::knife_update_subclass );
		if ( update_subclass )
		{
			memory::call<void>( update_subclass, weapon );
		}

		const auto def = g_econ_item_system.find_def( static_cast< std::int16_t >( def_index ) );
		if ( def && !def->model_player.empty() )
		{
			const auto set_model = PATTERN( patterns::agent_set_model );
			if ( set_model )
			{
				memory::call<void>( set_model, weapon, def->model_player.c_str() );
			}
		}
		else
		{
			const auto model_path = memory::call<const char*>( PATTERN( patterns::weapon_get_model_path ), iv );
			if ( model_path && *model_path )
			{
				const auto set_model = PATTERN( patterns::set_player_model );
				if ( set_model )
				{
					memory::call<void>( set_model, weapon, model_path );
				}
			}
		}
	}

	void knives::rebuild_paint( std::uintptr_t weapon, std::uintptr_t iv, std::uintptr_t pawn, const econ_item_system::paint_kit* pk )
	{
		const auto mesh_mask = ( pk && pk->legacy_model ) ? 2ull : 1ull;

		detail::set_mesh_group_mask( weapon, mesh_mask );

		if ( pk )
		{
			detail::build_modern_skin( iv, weapon );
		}
		else
		{
			memory::call_vfunc<void>( weapon, 10, 1 );
		}

		if ( pawn )
		{
			const auto view_model = this->find_hud_model_weapon( pawn );
			if ( view_model )
			{
				detail::set_mesh_group_mask( view_model, mesh_mask );

				if ( pk )
				{
					detail::build_modern_skin( iv, view_model );
				}
			}
		}
	}

	void knives::update_view_model( std::uintptr_t pawn, std::uintptr_t iv, const econ_item_system::paint_kit* pk )
	{
		if ( !pawn )
		{
			return;
		}

		const auto view_model = this->find_hud_model_weapon( pawn );
		if ( !view_model )
		{
			return;
		}

		const auto mesh_mask = ( pk && pk->legacy_model ) ? 2ull : 1ull;
		detail::set_mesh_group_mask( view_model, mesh_mask );

		if ( pk )
		{
			detail::build_modern_skin( iv, view_model );
		}
	}

	std::uintptr_t knives::find_hud_model_weapon( std::uintptr_t pawn )
	{
		const auto arms_handle = memory::read<std::uint32_t>( pawn + SCHEMA( "C_CSPlayerPawn", "m_hHudModelArms"_hash ) );
		if ( !arms_handle )
		{
			return 0;
		}

		const auto arms = systems::g_entities.lookup( arms_handle );
		if ( !arms )
		{
			return 0;
		}

		const auto arms_scene_node = memory::read<std::uintptr_t>( arms + SCHEMA( "C_BaseEntity", "m_pGameSceneNode"_hash ) );
		if ( !arms_scene_node )
		{
			return 0;
		}

		auto child = memory::read<std::uintptr_t>( arms_scene_node + SCHEMA( "CGameSceneNode", "m_pChild"_hash ) );
		while ( child && child > 0x10000 )
		{
			const auto owner = memory::read<std::uintptr_t>( child + SCHEMA( "CGameSceneNode", "m_pOwner"_hash ) );
			if ( owner && owner > 0x10000 )
			{
				const auto name = systems::g_entities.get_schema_name( owner );
				if ( name && fnv1a::runtime_hash( name ) == "C_CS2HudModelWeapon"_hash )
				{
					return owner;
				}
			}

			child = memory::read<std::uintptr_t>( child + SCHEMA( "CGameSceneNode", "m_pNextSibling"_hash ) );
		}

		return 0;
	}

	void knives::clear_hud_icon( std::uintptr_t iv, std::uintptr_t weapon )
	{
		if ( iv )
		{
			memory::write<std::uintptr_t>( iv + 0x200, 0 );
		}

		if ( !weapon )
		{
			return;
		}

		__try
		{
			const auto hud = memory::call<std::uintptr_t>(PATTERN (patterns::find_hud_element), "HudWeaponSelection" );
			if ( !hud )
			{
				return;
			}

			const auto selection = hud - 0x98;
			const auto count = memory::read<int>( selection + 0x50 );
			const auto entries = memory::read<std::uintptr_t>( selection + 0x58 );
			if ( !entries || count <= 0 || count > 64 )
			{
				return;
			}

			for ( auto i = count - 1; i >= 0; --i )
			{
				const auto handle = memory::read<int>( entries + static_cast< std::uintptr_t >( i ) * 0x48 + 0x38 );
				if ( handle < 0 )
				{
					continue;
				}

				const auto hud_weapon = systems::g_entities.get_by_index( handle & 0x7fff );
				if ( hud_weapon == weapon )
				{
					const auto fn = PATTERN( patterns::clear_hud_weapon );
					if ( fn )
					{
						memory::call<void>( fn, selection, i, 0 );
					}
					return;
				}
			}
		}
		__except ( EXCEPTION_EXECUTE_HANDLER )
		{
		}
	}

	void knives::schedule_hud_clear( std::uintptr_t iv, std::uintptr_t weapon )
	{
		if ( this->m_pending_hud_iv )
		{
			this->clear_hud_icon( this->m_pending_hud_iv, this->m_pending_hud_weapon );
		}

		this->clear_hud_icon( iv, weapon );

		this->m_pending_hud_iv = iv;
		this->m_pending_hud_weapon = weapon;
		this->m_hud_clear_time = std::chrono::steady_clock::now( );
	}

	void knives::process_hud_clear( )
	{
		if ( !this->m_pending_hud_iv )
		{
			return;
		}

		const auto elapsed = std::chrono::steady_clock::now( ) - this->m_hud_clear_time;
		if ( elapsed < std::chrono::milliseconds( 250 ) )
		{
			return;
		}

		this->clear_hud_icon( this->m_pending_hud_iv, this->m_pending_hud_weapon );
		this->m_pending_hud_iv = 0;
		this->m_pending_hud_weapon = 0;
	}

} // namespace features::changer