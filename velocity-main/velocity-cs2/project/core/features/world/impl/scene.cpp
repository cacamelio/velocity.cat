#include <pch/pch.hpp>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <utilities/memory/memory.hpp>
#include <utilities/addresses/addresses.hpp>
#include <utilities/logging/logging.hpp>
#include <core/systems/systems.hpp>
#include <core/settings.hpp>
#include <core/hooks/hooks.hpp>
#include <protection/game_addresses.hpp>
#include "../world.hpp"

namespace features::world {


	void scene::update_gradient_fog () const {
		static const auto o_fog_start = SCHEMA ("C_GradientFog", "m_flFogStartDistance"_hash);
		static const auto o_fog_end = SCHEMA ("C_GradientFog", "m_flFogEndDistance"_hash);
		static const auto o_height_fog = SCHEMA ("C_GradientFog", "m_bHeightFogEnabled"_hash);
		static const auto o_far_z = SCHEMA ("C_GradientFog", "m_flFarZ"_hash);
		static const auto o_max_opacity = SCHEMA ("C_GradientFog", "m_flFogMaxOpacity"_hash);
		static const auto o_falloff = SCHEMA ("C_GradientFog", "m_flFogFalloffExponent"_hash);
		static const auto o_vertical = SCHEMA ("C_GradientFog", "m_flFogVerticalExponent"_hash);
		static const auto o_color = SCHEMA ("C_GradientFog", "m_fogColor"_hash);
		static const auto o_strength = SCHEMA ("C_GradientFog", "m_flFogStrength"_hash);
		static const auto o_start_disabled = SCHEMA ("C_GradientFog", "m_bStartDisabled"_hash);
		static const auto o_enabled = SCHEMA ("C_GradientFog", "m_bIsEnabled"_hash);

		if (!o_fog_end || !o_max_opacity || !o_color || !o_enabled) {
			return;
		}

		const auto& w = settings::g_world.m_weather;

		const auto draw_distance = w.fog_draw_distance.value;
		const auto falloff = 0.5f + w.fog_anisotropy.value * 8.0f;
		const auto vertical_exp = 0.75f + (1.0f - w.fog_anisotropy.value) * 5.25f;

		const auto& fog_rgba = w.fog_color.value;

		for (auto i = 0; i < 2048; ++i) {
			const auto entity = systems::g_entities.get_by_index (i);
			if (!entity) {
				continue;
			}

			const auto* name = systems::g_entities.get_schema_name (entity);
			if (!name) {
				continue;
			}

			if (fnv1a::runtime_hash (name) != "C_GradientFog"_hash) {
				continue;
			}

			if (o_fog_start) {
				memory::write<float> (entity + o_fog_start, 0.0f);
			}

			memory::write<float> (entity + o_fog_end, draw_distance);

			if (o_height_fog) {
				memory::write<bool> (entity + o_height_fog, false);
			}

			if (o_far_z) {
				memory::write<float> (entity + o_far_z, draw_distance);
			}

			memory::write<float> (entity + o_max_opacity, w.fog_density.value);

			if (o_falloff) {
				memory::write<float> (entity + o_falloff, falloff);
			}

			if (o_vertical) {
				memory::write<float> (entity + o_vertical, vertical_exp);
			}

			memory::write<xdraw::color> (entity + o_color, fog_rgba);

			if (o_strength) {
				memory::write<float> (entity + o_strength, 1.0f);
			}

			if (o_start_disabled) {
				memory::write<bool> (entity + o_start_disabled, false);
			}

			memory::write<bool> (entity + o_enabled, true);
		}
	}

	void scene::discover_skyboxes () {
		this->m_skyboxes.clear ();

		static constexpr const char* k_skybox_names[ ]{
			"Map default", "Vertigo", "Mirage", "Dust 2", "Nuke", "Anubis", "Overpass", "Train",
			"Aztec", "Italy", "Office", "Cloudy", "Rain Night", "Daylight", "Jungle", "Sunset"
		};
		static constexpr const char* k_skybox_paths[ ]{
			"",
			"materials/skybox/sky_de_vertigo_exr_c70a3937.vtex",
			"materials/skybox/sky_de_mirage_exr_71e5f2a1.vtex",
			"materials/skybox/sky_de_dust2_exr_908a35ba.vtex",
			"materials/skybox/sky_de_nuke_exr_f04e84b2.vtex",
			"materials/skybox/sky_de_annubis_exr_2c5e0b53.vtex",
			"materials/skybox/sky_de_overpass_01_exr_f8534391.vtex",
			"materials/skybox/sky_de_train03_exr_4fdb8a38.vtex",
			"materials/skybox/sky_hr_aztec_02_exr_f84f8de9.vtex",
			"materials/skybox/cs_italy_s2_skybox_sunset_2_exr_e56cedf6.vtex",
			"materials/skybox/sky_cs_office_45_0_exr_d0152542.vtex",
			"materials/skybox/sky_csgo_cloudy01_cube_pfm_f9a0b177.vtex",
			"materials/skybox/sky_rain_night_01_exr_8d775aee.vtex",
			"materials/skybox/sky_cs15_daylight01_hdr_cube_pfm_a4b050d1.vtex",
			"materials/skybox/jungle_cube_pfm_bc16d813.vtex",
			"materials/skybox/tests/src/lightingtest_sky_sunset_light_exr_f7b19a45.vtex"
		};

		for ( auto i = 0ull; i < std::size( k_skybox_names ); ++i )
		{
			this->m_skyboxes.push_back ( { k_skybox_names[ i ], k_skybox_paths[ i ] } );
		}

		std::string skybox_directory{};
		{
			std::array<wchar_t, 32768> module_path{};
			const auto length = GetModuleFileNameW ( nullptr, module_path.data ( ), static_cast<DWORD>( module_path.size ( ) ) );
			if ( length && length < module_path.size ( ) )
			{
				std::filesystem::path root { module_path.data ( ), module_path.data ( ) + length };
				std::error_code error;
				for ( auto depth = 0; depth < 6 && root.has_parent_path ( ); ++depth )
				{
					root = root.parent_path ( );
					const auto candidate = root / L"game" / L"csgo" / L"materials" / L"skybox";
					if ( std::filesystem::is_directory ( candidate, error ) )
					{
						skybox_directory = candidate.string ( );
						break;
					}
					error.clear ( );
				}
			}
		}

		if ( skybox_directory.empty ( ) )
		{
			return;
		}

		WIN32_FIND_DATAA find_data {};
		const auto handle = FindFirstFileA ((skybox_directory + "\\*.vtex_c").c_str (), &find_data);

		if (handle == INVALID_HANDLE_VALUE) {
			logging::console::print (xs ("failed to enumerate skybox directory."));
			return;
		}

		const auto strip_suffix = [] (std::string& name, std::initializer_list<const char*> suffixes) {
			for (const auto* suffix : suffixes) {
				if (name.size () >= strlen (suffix) && name.compare (name.size () - strlen (suffix), strlen (suffix), suffix) == 0) {
					name.resize (name.size () - strlen (suffix));
					return;
				}
			}
		};

		const auto strip_hash = [] (std::string& name) {
			const auto pos = name.rfind ('_');
			if (pos != std::string::npos && name.size () - pos - 1 == 8) {
				name.resize (pos);
			}
		};

		do {
			std::string filename = find_data.cFileName;

			auto resource_path = xs ("materials/skybox/") + filename;
			if (resource_path.size () > 2 && resource_path.compare (resource_path.size () - 2, 2, xs ("_c")) == 0) {
				resource_path.resize (resource_path.size () - 2);
			}

			auto display_name = filename;
			strip_suffix (display_name, {".vtex_c"});
			strip_hash (display_name);
			strip_suffix (display_name, {"_cube_tga", "_cube_pfm", "_png", "_exr", "_pfm", "_tga"});

			if (display_name.empty ()) {
				continue;
			}

			this->m_skyboxes.push_back ({std::move (display_name), std::move (resource_path)});

		} while (FindNextFileA (handle, &find_data));

		FindClose (handle);

		std::ranges::sort (this->m_skyboxes, {}, &skybox_entry::display_name);

		const auto to_remove = std::ranges::unique (this->m_skyboxes, {}, &skybox_entry::display_name);
		this->m_skyboxes.erase (to_remove.begin (), to_remove.end ());
	}

	void scene::reset_skybox_state () {
		this->m_custom_sky_material = 0;
		this->m_loaded_skybox_index = -1;
		this->m_active_material_binding = 0;
		this->m_active_original_material = 0;
		this->m_active_skybox_descriptor = 0;
		this->m_active_sky_tinted = false;
	}

	void scene::on_frame_stage_notify () {
		const auto local = systems::g_local.get ();

		if (!local.pawn || !local.is_alive) {
			this->reset_skybox_state ();
			return;
		}

		const auto& config = settings::g_world.m_scene.skybox;
		if (!config.custom_skybox || this->m_skyboxes.empty ()) {
			return;
		}

		if (config.selected_skybox != this->m_loaded_skybox_index) {
			const auto idx = std::clamp (config.selected_skybox.value, 0, static_cast<int>(this->m_skyboxes.size ()) - 1);
			this->load_skybox_material (this->m_skyboxes [idx].resource_path.c_str ());
			this->m_loaded_skybox_index = idx;
		}
	}

	void scene::on_draw_skybox_array_pre (std::uintptr_t mesh_array, int mesh_count) {
		this->m_active_material_binding = 0;
		this->m_active_original_material = 0;
		this->m_active_skybox_descriptor = 0;
		this->m_active_sky_tinted = false;

		if (!mesh_array || mesh_count <= 0 || !systems::g_local.get().pawn) {
			return;
		}

		const auto& config = settings::g_world.m_scene.skybox;
		const auto replace_material = config.custom_skybox.value && this->m_custom_sky_material;
		if (!replace_material && !config.custom_color.value) {
			return;
		}

		// Current scenesystem sky records use a 0x70-byte stride; the final
		// record stores its descriptor pointer at -0x58.
		const auto skybox_object = memory::safe_read<std::uintptr_t>(mesh_array + (static_cast<std::size_t>(mesh_count) * 0x70) - 0x58);
		if (!skybox_object || !*skybox_object) {
			return;
		}
		this->m_active_skybox_descriptor = *skybox_object;

		if (replace_material) {
			const auto material_binding = memory::safe_read<std::uintptr_t>(*skybox_object + 0xD0);
			const auto original_material = (material_binding && *material_binding)
				? memory::safe_read<std::uintptr_t>(*material_binding)
				: std::nullopt;
			if (original_material && *original_material) {
				this->m_active_material_binding = *material_binding;
				this->m_active_original_material = *original_material;
				memory::write<std::uintptr_t>(*material_binding, this->m_custom_sky_material);
			}
		}

		if (config.custom_color.value) {
			const auto original_color = memory::safe_read<std::array<float, 3>>(*skybox_object + 0xE8);
			const auto color = config.skybox_color.value.to_float();
			const std::array<float, 3> replacement{ color[0], color[1], color[2] };
			if (original_color) {
				this->m_active_original_sky_color = *original_color;
				this->m_active_sky_tinted = true;
				memory::write<std::array<float, 3>>(*skybox_object + 0xE8, replacement);
			}
		}
	}

	void scene::on_draw_skybox_array_post (std::uintptr_t, int) {
		if (this->m_active_material_binding && this->m_active_original_material) {
			memory::write<std::uintptr_t>(this->m_active_material_binding, this->m_active_original_material);
		}

		if (this->m_active_sky_tinted && this->m_active_skybox_descriptor) {
			memory::write<std::array<float, 3>>(this->m_active_skybox_descriptor + 0xE8, this->m_active_original_sky_color);
		}

		this->m_active_material_binding = 0;
		this->m_active_original_material = 0;
		this->m_active_skybox_descriptor = 0;
		this->m_active_sky_tinted = false;
	}

	void scene::on_light_scene_object_pre (std::uintptr_t object) const {
		if (!object) {
			return;
		}

		const auto lighting_on = settings::g_world.m_scene.lighting.value;
		const auto ambient_on = settings::g_world.m_scene.ambient.value;

		if (!lighting_on && !ambient_on) {
			if (const auto it = this->m_light_backups.find (object); it != this->m_light_backups.end ()) {
				memory::write<std::array<float, 3>> (object + 0xe4, it->second);
				this->m_light_backups.erase (it);
			}
			return;
		}

		const auto current = memory::safe_read<std::array<float, 3>> (object + 0xe4);
		if (!current) {
			return;
		}

		if (this->m_light_backups.find (object) == this->m_light_backups.end ()) {
			this->m_light_backups.emplace (object, *current);
		}

		auto color = *current;
		if (lighting_on) {
			const auto col = settings::g_world.m_scene.lighting_color.value.to_float ();
			const auto intensity = settings::g_world.m_scene.lighting_intensity.value;
			color = { col [0] * intensity, col [1] * intensity, col [2] * intensity };
		}

		if (ambient_on) {
			const auto col = settings::g_world.m_scene.ambient_color.value.to_float ();
			const auto scale = settings::g_world.m_scene.ambient_intensity.value * 0.35f;
			color [0] += col [0] * scale;
			color [1] += col [1] * scale;
			color [2] += col [2] * scale;
		}

		memory::write<std::array<float, 3>> (object + 0xe4, color);
	}

	void scene::on_light_scene_object_post (std::uintptr_t object) const {
		(void)object;
	}

	void scene::on_draw_scene_object_array (std::uintptr_t object_array) const {
		if (!object_array || !settings::g_world.m_scene.world_setting.value) {
			for (const auto& [address, original] : this->m_light_data_backups) {
				memory::write<xdraw::color> (address, original);
			}
			this->m_light_data_backups.clear ();
			return;
		}

		const auto object_data = memory::safe_read<std::uintptr_t>(object_array + 0x8);
		if (!object_data || !*object_data) {
			return;
		}

		const auto light_data_queue = memory::safe_read<std::uintptr_t>(addresses::globals::light_data_queue);
		if (!light_data_queue || !*light_data_queue) {
			return;
		}

		const auto light_data_base = memory::safe_read<std::uintptr_t>(*light_data_queue + 0x18);
		if (!light_data_base || !*light_data_base) {
			return;
		}

		const auto count = memory::safe_read<int>(*object_data + 0x4);
		// +0x30 is the source index-array pointer; +0x38 is the output record index.
		const auto index = memory::safe_read<int>(*object_data + 0x38);
		if (!count || !index || *count <= 0 || *count > (1 << 20) || *index < 0 || *index > (1 << 22)) {
			return;
		}

		const auto& configured = settings::g_world.m_scene.world_color.value;
		for (auto i = 0; i < *count; ++i) {
			const auto color_addr = *light_data_base + ((static_cast<std::size_t>(*index) + i) << 5);
			const auto current = memory::safe_read<xdraw::color>(color_addr);
			if (!current) {
				continue;
			}

			if (this->m_light_data_backups.find (color_addr) == this->m_light_data_backups.end ()) {
				this->m_light_data_backups.emplace (color_addr, *current);
			}

			memory::write<xdraw::color>(color_addr, { configured.r, configured.g, configured.b, current->a });
		}
	}

	void scene::on_draw_scene_object (std::uintptr_t batch, int batch_count) const {
		if (!batch) {
			return;
		}

		const auto& config = settings::g_world.m_scene.skybox;
		if (!config.custom_color.value && !settings::g_world.m_scene.world_setting.value) {
			return;
		}

		constexpr std::array cloud_materials
		{
			"materials/effects/clouds_001.vmat"_hash,
			"materials/de_vertigo/vertigo_clouds_001.vmat"_hash,
			"materials/models/props/de_nuke/hr_nuke/nuke_skydome_001/nuke_clouds_003.vmat"_hash,
			"materials/models/props/de_nuke/hr_nuke/nuke_skydome_001/nuke_clouds_002.vmat"_hash,
			"materials/models/props/de_nuke/hr_nuke/nuke_skydome_001/nuke_clouds_001.vmat"_hash
		};

		constexpr std::array sun_materials
		{
			"materials/sun/overlay.vmat"_hash,
			"materials/effects/glows/sun_glow_001.vmat"_hash,
			"materials/effects/glows/sun_disc_glow_001.vmat"_hash,
			"materials/effects/glows/sun_disc_glow_003.vmat"_hash,
			"materials/effects/glows/sun_disc_glow_004.vmat"_hash,
			"materials/de_train/hr_train_s2/effects/sun_disc_glow_01_clouded.vmat"_hash
		};

		for (auto i = 0; i < batch_count; ++i) {
			// Current scenesystem.dll mesh primitives are 0x70 bytes.
			const auto mesh = batch + (static_cast<std::size_t> (i) * 0x70);
			const auto material = memory::read<std::uintptr_t> (mesh + 0x20);

			if (!material) {
				continue;
			}

			const auto material_hash = fnv1a::runtime_hash (memory::call_vfunc<const char*> (material, 0));
			if (!material_hash) {
				continue;
			}

			const auto is_cloud = std::ranges::contains (cloud_materials, material_hash);
			const auto is_sun = std::ranges::contains (sun_materials, material_hash);

			if ((is_cloud || is_sun) && config.custom_color.value) {
				const auto& color = is_cloud ? config.cloud_color.value : config.sun_color.value;
				this->m_mesh_color_backups.emplace_back (mesh + 0x50, memory::read<std::uint32_t> (mesh + 0x50));
				memory::write<std::uint32_t> (mesh + 0x50, color);
			} else if (!is_cloud && !is_sun && settings::g_world.m_scene.world_setting.value) {
				this->m_mesh_color_backups.emplace_back (mesh + 0x50, memory::read<std::uint32_t> (mesh + 0x50));
				memory::write<std::uint32_t> (mesh + 0x50, settings::g_world.m_scene.world_color.value);
			}
		}
	}

	void scene::on_draw_scene_object_post () const {
		for (const auto& [address, original] : this->m_mesh_color_backups) {
			memory::write<std::uint32_t> (address, original);
		}
		this->m_mesh_color_backups.clear ();
	}

	bool scene::on_setup_fog (__m128i* output, int* mode) const {
		const auto& fog = settings::g_world.m_weather;
		if (!fog.fog_enabled.value || !output || !mode) {
			return false;
		}

		const auto set_param_i = PATTERN (patterns::set_shader_param_i);
		if (!set_param_i)
		{
			return false;
		}

		constexpr std::uint32_t k_gradient_fog{ 0x4B01FF63 };
		constexpr std::uint32_t k_gradient_fog_2{ 0x0AA49C2A };
		constexpr std::uint32_t k_gradient_fog_3{ 0xFBF6448D };
		constexpr std::uint32_t k_enable_gradient_fog{ 0x6E0FAD7E };

		const auto falloff = 0.5f + fog.fog_anisotropy.value * 8.0f;
		const auto& color = fog.fog_color.value;
		__m128 params = _mm_set_ps (0.0f, 0.0f, fog.fog_draw_distance.value, 0.0f);
		__m128 params_2 = _mm_set_ps (0.0f, 0.0f, falloff, fog.fog_density.value);
		__m128 params_3 = _mm_set_ps (0.0f, static_cast<float>(color.b) / 255.0f, static_cast<float>(color.g) / 255.0f, static_cast<float>(color.r) / 255.0f);

		hooks::cheat::call_original_set_shader_param( output, k_gradient_fog, reinterpret_cast< __m128i* >( &params ) );
		hooks::cheat::call_original_set_shader_param( output, k_gradient_fog_2, reinterpret_cast< __m128i* >( &params_2 ) );
		hooks::cheat::call_original_set_shader_param( output, k_gradient_fog_3, reinterpret_cast< __m128i* >( &params_3 ) );
		memory::call<std::uintptr_t> (set_param_i, output + 17, k_enable_gradient_fog, 1);
		*mode = 0;
		return true;
	}

	void scene::on_get_scene_param (__m128* out_buffer, std::uint32_t hash) const {
		if (settings::g_world.m_scene.dof.value && hash == 0x2ACAB07C) {
			float* f = reinterpret_cast<float*>(out_buffer);
			f [0] = settings::g_world.m_scene.dof_near_blurry;
			f [1] = settings::g_world.m_scene.dof_near_crisp;
			f [2] = settings::g_world.m_scene.dof_far_crisp;
			f [3] = settings::g_world.m_scene.dof_far_blurry;
		}

		if (settings::g_world.m_scene.ambient.value && hash == 0xFF90C40E) {
			const auto& c = settings::g_world.m_scene.ambient_color;
			const float i = settings::g_world.m_scene.ambient_intensity;

			float* f = reinterpret_cast<float*>(out_buffer);
			f [0] = (c.value.r / 255.0f) * i;
			f [1] = (c.value.g / 255.0f) * i;
			f [2] = (c.value.b / 255.0f) * i;
			f [3] = (c.value.a / 255.0f) * i;
		}

		if (settings::g_world.m_weather.wind.value && hash == 0xEB0D997E) {
			float* f = reinterpret_cast<float*>(out_buffer);
			f [0] = settings::g_world.m_weather.wind_strength;
			f [1] = settings::g_world.m_weather.wind_frequency;
			f [2] = settings::g_world.m_weather.wind_strength;
			f [3] = settings::g_world.m_weather.wind_frequency;
		}
	}

	void scene::on_set_shader_param (__m128i*& value, std::uint32_t hash) const {
		static __m128 dof_val;
		static __m128 wind_strength_frequency_val;
		static __m128 bloom_scale_val;
		static __m128 bloom_threshold_val;
		static __m128 bloom_width_val;
		static __m128 bloom_strength_val;
		static __m128 bloom_skybox_val;
		static __m128 gamma_val;
		static __m128 wetness_sky_val;
		static __m128 wetness_density_val;
		static __m128 wetness_timer_val;
		static __m128 ambient_val;

		if (settings::g_world.m_scene.dof.value && hash == 0x2ACAB07C) {
			dof_val = _mm_set_ps (settings::g_world.m_scene.dof_far_blurry, settings::g_world.m_scene.dof_far_crisp, settings::g_world.m_scene.dof_near_crisp, settings::g_world.m_scene.dof_near_blurry);
			value = reinterpret_cast<__m128i*>(&dof_val);
		}

		const auto& weather = settings::g_world.m_weather;
		if (weather.wind.value && hash == 0xEB0D997E) {
			wind_strength_frequency_val = _mm_set_ps (weather.wind_frequency.value, weather.wind_strength.value, weather.wind_frequency.value, weather.wind_strength.value);
			value = reinterpret_cast<__m128i*>(&wind_strength_frequency_val);
		}

		if (settings::g_world.m_scene.bloom.value) {
			const auto t = settings::g_world.m_scene.bloom_value;
			if (hash == 0x565EAF76) {
				bloom_scale_val = _mm_set_ps1 (0.3f + t * 1.2f);
				value = (__m128i*) & bloom_scale_val;
			} else if (hash == 0xBA98A9B0) {
				bloom_threshold_val = _mm_set_ps1 (1.5f - t * 1.2f);
				value = (__m128i*) & bloom_threshold_val;
			} else if (hash == 0x2AE72B37) {
				bloom_width_val = _mm_set_ps1 (0.5f + t * 1.5f);
				value = (__m128i*) & bloom_width_val;
			} else if (hash == 0xB692902E) {
				bloom_strength_val = _mm_set_ps1 (0.2f + t * 0.6f);
				value = (__m128i*) & bloom_strength_val;
			} else if (hash == 0x1313A424) {
				bloom_skybox_val = _mm_set_ps1 (0.1f + t * 0.4f);
				value = (__m128i*) & bloom_skybox_val;
			}
		}

		if (settings::g_world.m_scene.gamma.value && hash == 0x24470A87) {
			gamma_val = _mm_set_ps1 (settings::g_world.m_scene.gamma_value);
			value = (__m128i*) & gamma_val;
		}

		if (weather.wetness.value && hash == 0x374C1B3C) {
			wetness_sky_val = _mm_set_ps1 (1.0f);
			value = reinterpret_cast<__m128i*>(&wetness_sky_val);
		} else if (weather.wetness.value && hash == 0x0F592812) {
			wetness_density_val = _mm_set_ps1 (weather.wetness_density.value);
			value = reinterpret_cast<__m128i*>(&wetness_density_val);
		} else if (weather.wetness.value && hash == 0x2DBEE393) {
			const auto seconds = static_cast<float>(GetTickCount64()) * 0.001f;
			wetness_timer_val = _mm_set_ps1 (seconds * weather.wetness_speed.value);
			value = reinterpret_cast<__m128i*>(&wetness_timer_val);
		}

		if (settings::g_world.m_scene.ambient.value && hash == 0xFF90C40E) {
			const auto& c = settings::g_world.m_scene.ambient_color.value;
			const auto intensity = settings::g_world.m_scene.ambient_intensity.value;
			ambient_val = _mm_set_ps ((c.a / 255.0f) * intensity, (c.b / 255.0f) * intensity, (c.g / 255.0f) * intensity, (c.r / 255.0f) * intensity);
			value = reinterpret_cast<__m128i*>(&ambient_val);
		}
	}

	void scene::load_skybox_material (const char* path) {
		this->m_custom_sky_material = 0;
		if (!path || !*path) {
			return;
		}

		if (const auto cached = this->m_skybox_materials.find (path); cached != this->m_skybox_materials.end ()) {
			this->m_custom_sky_material = cached->second.material;
			return;
		}

		struct buffer_string {
			std::uint32_t m_unknown1 {};
			std::uint32_t m_unknown2 {0xc00000c8};

			union {
				std::uintptr_t m_str_ptr;
				std::uint8_t data [0xc8];
			};

			std::uintptr_t m_unknown3 {};
			std::uintptr_t m_unknown4 {};
		} buffer;

		const auto init_path_buffer = PATTERN (patterns::init_particle_path_buffer);
		const auto precache_resource = PATTERN (patterns::resource_system_precache);
		if (!init_path_buffer || !precache_resource || !addresses::globals::resource_system) {
			return;
		}

		memory::call<void> (init_path_buffer, &buffer, path);
		buffer.m_unknown4 = 'xetv';

		memory::call<void> (precache_resource, addresses::globals::resource_system, &buffer, "");

		memory::call<void> (init_path_buffer, &buffer, path);
		buffer.m_unknown4 = 'xetv';

		const auto binding = memory::call_vfunc<std::uintptr_t> (addresses::globals::resource_system, 79, &buffer, 0ll);
		const auto texture = binding ? memory::safe_read<std::uintptr_t>(binding) : std::nullopt;
		if (!texture || !*texture) {
			return;
		}

		const auto material_source = std::format(
			R"VMAT(<!-- kv3 encoding:text:version{{e21c7f3c-8a33-41c5-9977-a76d3a32aa0d}} format:generic:version{{7412167c-06e9-4698-aff2-e63eb59037e7}} -->
{{
	Shader = "sky.vfx"
	g_flBrightnessExposureBias = 0.0
	g_flRenderOnlyExposureBias = 0.0
	SkyTexture = resource:"{}"
	g_tSkyTexture = resource:"{}"
}}
)VMAT",
			path, path);
		const auto material_name = std::format("velocity_skybox_{:08x}", fnv1a::runtime_hash(path));
		const auto material = systems::materials::load(material_source.c_str(), material_name.c_str());
		if (!material) {
			return;
		}

		this->m_skybox_materials.emplace (path, cached_sky_material{ binding, material });
		this->m_custom_sky_material = material;
	}

} // namespace features::world