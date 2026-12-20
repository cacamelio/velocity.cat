#include <pch/pch.hpp>

#include <protection/game_addresses.hpp>

namespace patterns {

	const ::protection::addresses::address_t& add_entity = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4889742410574883EC2041B9FF7F0000418BC04123C1488BF24183F8FF488BF9440F45C84181F90040000073??FF8120210000"),
		::protection::addresses::address_type::pattern,
		"client.dll:4889742410574883EC2041B9FF7F0000418BC04123C1488BF24183F8FF488BF9440F45C84181F90040000073??FF8120210000");

	const ::protection::addresses::address_t& analyze_pe_module = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488BC4554156488D68C84881EC28010000488958080F57C048897010488BD9"),
		::protection::addresses::address_type::pattern,
		"client.dll:488BC4554156488D68C84881EC28010000488958080F57C048897010488BD9");

	const ::protection::addresses::address_t& base_fire_guns_get_inaccuracy = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????84C00F84C6FEFFFF"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????84C00F84C6FEFFFF");

	const ::protection::addresses::address_t& build_diagnostic_response = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:8954241053565741544155415641574881ECE0090000488BD948898C24380100004533E44533C033D2488D8C24A0000000E8????????488D05????????"),
		::protection::addresses::address_type::pattern,
		"client.dll:8954241053565741544155415641574881ECE0090000488BD948898C24380100004533E44533C033D2488D8C24A0000000E8????????488D05????????");

	const ::protection::addresses::address_t& button_state_alloc = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B54CA088D4101894708EB16488B0F>E8????????488BD0488BCF-80"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B54CA088D4101894708EB16488B0F>E8????????488BD0488BCF-80");

	const ::protection::addresses::address_t& cmd_interpreter = ADDRESS_IMPL(
		::protection::addresses::hash("rendersystemdx11.dll:>E8????????4183BDC000000000"),
		::protection::addresses::address_type::pattern,
		"rendersystemdx11.dll:>E8????????4183BDC000000000");

	const ::protection::addresses::address_t& create_move = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:FFFFFFFF488D05*????????48890D????????+28~"),
		::protection::addresses::address_type::pattern,
		"client.dll:FFFFFFFF488D05*????????48890D????????+28~");

	const ::protection::addresses::address_t& csgo_input = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:84C0740C488D0D*????????E8????????"),
		::protection::addresses::address_type::pattern,
		"client.dll:84C0740C488D0D*????????E8????????");

	const ::protection::addresses::address_t& draw_flash_effect = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:85D20F88????????48894C24??5556"),
		::protection::addresses::address_type::pattern,
		"client.dll:85D20F88????????48894C24??5556");

	const ::protection::addresses::address_t& draw_legs = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4C8BDC555356574156"),
		::protection::addresses::address_type::pattern,
		"client.dll:4C8BDC555356574156");

	const ::protection::addresses::address_t& draw_overhead = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:40534883EC??488BD983FA??75??"),
		::protection::addresses::address_type::pattern,
		"client.dll:40534883EC??488BD983FA??75??");

	const ::protection::addresses::address_t& draw_scene_object = ADDRESS_IMPL(
		::protection::addresses::hash("scenesystem.dll:488D05*????????488907488B7C2448+8~"),
		::protection::addresses::address_type::pattern,
		"scenesystem.dll:488D05*????????488907488B7C2448+8~");

	const ::protection::addresses::address_t& draw_scene_object_array = ADDRESS_IMPL(
		::protection::addresses::hash("scenesystem.dll:488BC4488950??488948??555356574154415541564157488DA8????????4881EC????????0F2970??"),
		::protection::addresses::address_type::pattern,
		"scenesystem.dll:488BC4488950??488948??555356574154415541564157488DA8????????4881EC????????0F2970??");

	const ::protection::addresses::address_t& dynamic_light_alloc = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488BD94533C0488B0D????????BA01000000>E8????????8B0B"),
		::protection::addresses::address_type::pattern,
		"client.dll:488BD94533C0488B0D????????BA01000000>E8????????8B0B");
	const ::protection::addresses::address_t& dynamic_light_manager = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488BD94533C0488B0D*????????BA01000000E8????????8B0B"),
		::protection::addresses::address_type::pattern,
		"client.dll:488BD94533C0488B0D*????????BA01000000E8????????8B0B");
	const ::protection::addresses::address_t& dynamic_light_time = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:40534883EC20488BD985D2741A488B05????????F30F104830"),
		::protection::addresses::address_type::pattern,
		"client.dll:40534883EC20488BD985D2741A488B05????????F30F104830");

	const ::protection::addresses::address_t& draw_skybox_array = ADDRESS_IMPL(
		::protection::addresses::hash("scenesystem.dll:4585C90F8E????????4C8BDC"),
		::protection::addresses::address_type::pattern,
		"scenesystem.dll:4585C90F8E????????4C8BDC");

	const ::protection::addresses::address_t& engine_client_cmd = ADDRESS_IMPL(
		::protection::addresses::hash("engine2.dll:488BC4488958??488968??488970??57415641574881EC????????0F2970??410FB6E9"),
		::protection::addresses::address_type::pattern,
		"engine2.dll:488BC4488958??488968??488970??57415641574881EC????????0F2970??410FB6E9");

	const ::protection::addresses::address_t& entity_list = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B0D*????????8BFBC1EB0E"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B0D*????????8BFBC1EB0E");

	const ::protection::addresses::address_t& filesystem_close = ADDRESS_IMPL(
		::protection::addresses::hash("filesystem_stdio.dll:>E8????????FFD34C8D5C2460498B5B40"),
		::protection::addresses::address_type::pattern,
		"filesystem_stdio.dll:>E8????????FFD34C8D5C2460498B5B40");

	const ::protection::addresses::address_t& find_hud_element = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:40534883EC??488B05????????488BD94885C074??48895C24"),
		::protection::addresses::address_type::pattern,
		"client.dll:40534883EC??488B05????????488BD94885C074??48895C24");

	const ::protection::addresses::address_t& frame_input_ring_base = ADDRESS_IMPL(
		::protection::addresses::hash("engine2.dll:488D05*????????0F1004C8"),
		::protection::addresses::address_type::pattern,
		"engine2.dll:488D05*????????0F1004C8");

	const ::protection::addresses::address_t& frame_input_ring_idx = ADDRESS_IMPL(
		::protection::addresses::hash("engine2.dll:486315*????????83FA0A7D61"),
		::protection::addresses::address_type::pattern,
		"engine2.dll:486315*????????83FA0A7D61");

	const ::protection::addresses::address_t& frame_stage_notify = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C241848896C2420574883EC40488BF9"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C241848896C2420574883EC40488BF9");

	const ::protection::addresses::address_t& game_entity_system = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B0D*????????EB028BC6"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B0D*????????EB028BC6");

	const ::protection::addresses::address_t& game_event_get_controller = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488D05*????????4D8BF8488901+80~"),
		::protection::addresses::address_type::pattern,
		"client.dll:488D05*????????4D8BF8488901+80~");

	const ::protection::addresses::address_t& game_event_get_float = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????0F28D8895C2420"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????0F28D8895C2420");

	const ::protection::addresses::address_t& game_event_get_int = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????3D00800000"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????3D00800000");

	const ::protection::addresses::address_t& game_event_get_pawn = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488D05*????????4D8BF8488901+88~"),
		::protection::addresses::address_type::pattern,
		"client.dll:488D05*????????4D8BF8488901+88~");

	const ::protection::addresses::address_t& game_event_get_string = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????85DB0F9FC3"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????85DB0F9FC3");

	const ::protection::addresses::address_t& game_event_manager = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B0D*????????488B01FF50??FFC3~"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B0D*????????488B01FF50??FFC3~");

	const ::protection::addresses::address_t& game_rules = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B0D*????????4C897010"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B0D*????????4C897010");

	const ::protection::addresses::address_t& game_scene_node_set_mesh_group = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????8B852C850100"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????8B852C850100");

	const ::protection::addresses::address_t& game_scene_node_set_skeleton = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????4084ED7417"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????4084ED7417");

	const ::protection::addresses::address_t& game_trace_manager = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B0D*????????488D3452~"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B0D*????????488D3452~");

	const ::protection::addresses::address_t& generate_primitives = ADDRESS_IMPL(
		::protection::addresses::hash("scenesystem.dll:488BC4488958204C8940184889501048894808"),
		::protection::addresses::address_type::pattern,
		"scenesystem.dll:488BC4488958204C8940184889501048894808");

	const ::protection::addresses::address_t& get_aim_punch = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:150000488D542420>E8????????F30F1015"),
		::protection::addresses::address_type::pattern,
		"client.dll:150000488D542420>E8????????F30F1015");

	const ::protection::addresses::address_t& get_bone_index = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:448B42??488B12E9"),
		::protection::addresses::address_type::pattern,
		"client.dll:448B42??488B12E9");

	const ::protection::addresses::address_t& get_glow_color = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????F30F10BE????????488BCF"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????F30F10BE????????488BCF");

	const ::protection::addresses::address_t& get_inaccuracy = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C24??5556574881EC????????440F298424"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C24??5556574881EC????????440F298424");

	const ::protection::addresses::address_t& get_interp_amount = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????418B9668030000"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????418B9668030000");

	const ::protection::addresses::address_t& get_interpolated_shoot_position = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:40555641564881EC20010000"),
		::protection::addresses::address_type::pattern,
		"client.dll:40555641564881EC20010000");

	const ::protection::addresses::address_t& get_net_channel = ADDRESS_IMPL(
		::protection::addresses::hash("engine2.dll:4C8B05????????4D85C07410"),
		::protection::addresses::address_type::pattern,
		"engine2.dll:4C8B05????????4D85C07410");

	const ::protection::addresses::address_t& glove_create_paint_kit = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C24??564883EC??488B01FF50"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C24??564883EC??488B01FF50");
	const ::protection::addresses::address_t& glove_set_body_group = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:E8????????EB0C488BCF"),
		::protection::addresses::address_type::pattern,
		"client.dll:E8????????EB0C488BCF");

	const ::protection::addresses::address_t& get_scene_param = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C240866410F6EC8488D1D????????660F70C9004C8BDA4C8BD10F1F40004533C0498BC266660F1F840000000000660F6FC1660F76000F50C885C9750F41FFC04883C0104183F80272E4"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C240866410F6EC8488D1D????????660F70C9004C8BDA4C8BD10F1F40004533C0498BC266660F1F840000000000660F6FC1660F76000F50C885C9750F41FFC04883C0104183F80272E4");

	const ::protection::addresses::address_t& get_spread = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:486391????????488B818803000085D278??4883FA0273??F30F10849050070000"),
		::protection::addresses::address_type::pattern,
		"client.dll:486391????????488B818803000085D278??4883FA0273??F30F10849050070000");

	const ::protection::addresses::address_t& get_tick_view_angles = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C2408574881ECF0000000F30F100A488D8C2410010000418BD8488BFAE8????????F30F104F04"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C2408574881ECF0000000F30F100A488D8C2410010000418BD8488BFAE8????????F30F104F04");

	const ::protection::addresses::address_t& get_transforms_for_hitbox_list = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C24??555657415441554881EC????????4963304D8BE0488BEA488BD985F6"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C24??555657415441554881EC????????4963304D8BE0488BEA488BD985F6");

	const ::protection::addresses::address_t& get_usercmd = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:40534883EC208BDAE8????????4C8BC0"),
		::protection::addresses::address_type::pattern,
		"client.dll:40534883EC208BDAE8????????4C8BC0");

	const ::protection::addresses::address_t& get_usercmd_base = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4883EC28>E8????????8B8010590000"),
		::protection::addresses::address_type::pattern,
		"client.dll:4883EC28>E8????????8B8010590000");

	const ::protection::addresses::address_t& get_view_angles = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:8B0D????????8BD3>E8????????F20F1000"),
		::protection::addresses::address_type::pattern,
		"client.dll:8B0D????????8BD3>E8????????F20F1000");

	const ::protection::addresses::address_t& get_world_group_handle = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????418B5F10"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????418B5F10");

	const ::protection::addresses::address_t& get_world_group_id = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B41304885C0740D488B40108B4838488BC2890AC3"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B41304885C0740D488B40108B4838488BC2890AC3");

	const ::protection::addresses::address_t& global_vars = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B05*????????448B4044"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B05*????????448B4044");

	const ::protection::addresses::address_t& handle_view_angles = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:FFFFFFFF488D05*????????48890D????????+40~"),
		::protection::addresses::address_type::pattern,
		"client.dll:FFFFFFFF488D05*????????48890D????????+40~");

	const ::protection::addresses::address_t& history_field_alloc = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????488BD0488D4E28"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????488BD0488D4E28");

	const ::protection::addresses::address_t& hud = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B05*????????4885C07471"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B05*????????4885C07471");

	const ::protection::addresses::address_t& hud_death_notice_clear = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:85C07509488D4EE0>E8????????488B5C2440"),
		::protection::addresses::address_type::pattern,
		"client.dll:85C07509488D4EE0>E8????????488B5C2440");

	const ::protection::addresses::address_t& hud_weapon_selection_update = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:498BE35FC3488BCB>E8????????488BCBE8????????"),
		::protection::addresses::address_type::pattern,
		"client.dll:498BE35FC3488BCB>E8????????488BCBE8????????");

	const ::protection::addresses::address_t& init_particle_path_buffer = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C24??574883EC??8B41??488D79"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C24??574883EC??8B41??488D79");

	const ::protection::addresses::address_t& init_particle_path_buffer_alt = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C24??574883EC??8B41??488D79"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C24??574883EC??8B41??488D79");

	const ::protection::addresses::address_t& is_enemy_on_radar = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C2408488974241048897C24205541544156488BEC4883EC504C8BF18BCAE8????????488BF04885C00F84"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C2408488974241048897C24205541544156488BEC4883EC504C8BF18BCAE8????????488BF04885C00F84");

	const ::protection::addresses::address_t& is_glowing = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:0000488BEA488BF9>E8????????4533F684C0"),
		::protection::addresses::address_type::pattern,
		"client.dll:0000488BEA488BF9>E8????????4533F684C0");

	const ::protection::addresses::address_t& item_system = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4883EC28488B05*????????4885C00F8581"),
		::protection::addresses::address_type::pattern,
		"client.dll:4883EC28488B05*????????4885C00F8581");

	const ::protection::addresses::address_t& kv3_alloc = ADDRESS_IMPL(
		::protection::addresses::hash("tier0.dll:>E8????????4C8BF0EB03"),
		::protection::addresses::address_type::pattern,
		"tier0.dll:>E8????????4C8BF0EB03");

	const ::protection::addresses::address_t& kv3_load = ADDRESS_IMPL(
		::protection::addresses::hash("tier0.dll:44242848897C2420>E8????????0FB6D88B4C2444"),
		::protection::addresses::address_type::pattern,
		"tier0.dll:44242848897C2420>E8????????0FB6D88B4C2444");

	const ::protection::addresses::address_t& level_initialization = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488D05*????????C6411000+B8~"),
		::protection::addresses::address_type::pattern,
		"client.dll:488D05*????????C6411000+B8~");

	const ::protection::addresses::address_t& level_shutdown = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4883EC??488B0D????????488D15????????4533C94533C0488B01FF50304885C074??488B0D????????488BD04C8B0141FF50404883C4??"),
		::protection::addresses::address_type::pattern,
		"client.dll:4883EC??488B0D????????488D15????????4533C94533C0488B01FF50304885C074??488B0D????????488BD04C8B0141FF50404883C4??");

	const ::protection::addresses::address_t& light_data_queue = ADDRESS_IMPL(
		::protection::addresses::hash("scenesystem.dll:488B05*????????48C1E104+8"),
		::protection::addresses::address_type::pattern,
		"scenesystem.dll:488B05*????????48C1E104+8");

	const ::protection::addresses::address_t& light_scene_object = ADDRESS_IMPL(
		::protection::addresses::hash("scenesystem.dll:>E8????????440F285C2460"),
		::protection::addresses::address_type::pattern,
		"scenesystem.dll:>E8????????440F285C2460");

	const ::protection::addresses::address_t& local_player_controller = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48391D*????????7504B001"),
		::protection::addresses::address_type::pattern,
		"client.dll:48391D*????????7504B001");

	const ::protection::addresses::address_t& log_internal = ADDRESS_IMPL(
		::protection::addresses::hash("tier0.dll:>E8????????448B55B3"),
		::protection::addresses::address_type::pattern,
		"tier0.dll:>E8????????448B55B3");

	const ::protection::addresses::address_t& material_create = ADDRESS_IMPL(
		::protection::addresses::hash("materialsystem2.dll:48895C24??48896C24??48897424??48897C24??41564881EC????????488B05????????488BF2"),
		::protection::addresses::address_type::pattern,
		"materialsystem2.dll:48895C24??48896C24??48897424??48897C24??41564881EC????????488B05????????488BF2");

	const ::protection::addresses::address_t& material_manager = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B0D*????????80A5E7000000EF"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B0D*????????80A5E7000000EF");

	const ::protection::addresses::address_t& net_client = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B0D*????????4C8D4520"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B0D*????????4C8D4520");

	const ::protection::addresses::address_t& override_view = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:A8000000488D05*????????4C89742420+78~"),
		::protection::addresses::address_type::pattern,
		"client.dll:A8000000488D05*????????4C89742420+78~");

	const ::protection::addresses::address_t& parse_report_hit = ADDRESS_IMPL (
		   ::protection::addresses::hash ("client.dll:48895C24184889742420574883EC20488D05??0E5A018BF2488901488BD9"),
		   ::protection::addresses::address_type::pattern,
		   "client.dll:48895C24184889742420574883EC20488D05??0E5A018BF2488901488BD9");

	const ::protection::addresses::address_t& particle_create_effect = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4C8BDC534881EC90000000F20F1005"),
		::protection::addresses::address_type::pattern,
		"client.dll:4C8BDC534881EC90000000F20F1005");

	const ::protection::addresses::address_t& particle_destroy_effect = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488D05????????0F29B424B0000000488987D8000000E8????????8B97E000000041B101450FB6C1488BC8>E8????????E8????????"),
		::protection::addresses::address_type::pattern,
		"client.dll:488D05????????0F29B424B0000000488987D8000000E8????????8B97E000000041B101450FB6C1488BC8>E8????????E8????????");

	const ::protection::addresses::address_t& particle_manager = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B35*????????44896C24??"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B35*????????44896C24??");

	const ::protection::addresses::address_t& particle_set_control_point = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4883EC58F3410F105104F3410F1009F3410F105908"),
		::protection::addresses::address_type::pattern,
		"client.dll:4883EC58F3410F105104F3410F1009F3410F105908");

	const ::protection::addresses::address_t& particle_set_entity_binding = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4154415541574881EC900000004D8BF9"),
		::protection::addresses::address_type::pattern,
		"client.dll:4154415541574881EC900000004D8BF9");

	const ::protection::addresses::address_t& particle_stop_effect = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:C6410800488D05*????????4889014533FF+18~"),
		::protection::addresses::address_type::pattern,
		"client.dll:C6410800488D05*????????4889014533FF+18~");

	const ::protection::addresses::address_t& planted_c4 = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B1D*????????488BD34C8B81"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B1D*????????488BD34C8B81");

	const ::protection::addresses::address_t& post_network_data_received = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C241048894C24085556574154415541564157488DAC24????????4881EC????????4C8BF1488B0D????????488B01FF90B8000000"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C241048894C24085556574154415541564157488DAC24????????4881EC????????4C8BF1488B0D????????488B01FF90B8000000");

	const ::protection::addresses::address_t& prediction_finish_move = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????488B8798010000"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????488B8798010000");

	const ::protection::addresses::address_t& prediction_player = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488905*????????488D15????????83FD"),
		::protection::addresses::address_type::pattern,
		"client.dll:488905*????????488D15????????83FD");

	const ::protection::addresses::address_t& prediction_process_movement = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????FFD3488B07"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????FFD3488B07");

	const ::protection::addresses::address_t& prediction_reset_pawn = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????C1EB09F6D3"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????C1EB09F6D3");

	const ::protection::addresses::address_t& prediction_seed = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:8B3D*????????488B03488BCB"),
		::protection::addresses::address_type::pattern,
		"client.dll:8B3D*????????488B03488BCB");

	const ::protection::addresses::address_t& prediction_set_pawn = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C24??574883EC2048C70100000000488BFA488BD94885D274??488B02"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C24??574883EC2048C70100000000488BFA488BD94885D274??488B02");

	const ::protection::addresses::address_t& prediction_set_state = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:8B81????????84D274??FFC08981????????C383E8018981????????75??80B9"),
		::protection::addresses::address_type::pattern,
		"client.dll:8B81????????84D274??FFC08981????????C383E8018981????????75??80B9");

	const ::protection::addresses::address_t& prediction_setup_move = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????488B074D8BC6"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????488B074D8BC6");

	const ::protection::addresses::address_t& prediction_state = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B0D*????????33D28B5B38"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B0D*????????33D28B5B38");

	const ::protection::addresses::address_t& prepare_scene_material = ADDRESS_IMPL(
		::protection::addresses::hash("materialsystem2.dll:48895C24084889742410574883EC30488B5920"),
		::protection::addresses::address_type::pattern,
		"materialsystem2.dll:48895C24084889742410574883EC30488B5920");

	const ::protection::addresses::address_t& process_input_event = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:CCCC48895C2408574883EC20C6410800488D05*????????488901488BD9+20~"),
		::protection::addresses::address_type::pattern,
		"client.dll:CCCC48895C2408574883EC20C6410800488D05*????????488901488BD9+20~");

	const ::protection::addresses::address_t& read_frame_input = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????4D8BC58BD3"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????4D8BC58BD3");

	const ::protection::addresses::address_t& remove_entity = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4889742410574883EC2041B9FF7F0000418BC04123C1488BF24183F8FF488BF9440F45C84181F90040000073??FF8920210000"),
		::protection::addresses::address_type::pattern,
		"client.dll:4889742410574883EC2041B9FF7F0000418BC04123C1488BF24183F8FF488BF9440F45C84181F90040000073??FF8920210000");

	const ::protection::addresses::address_t& render_crosshair = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C2408574883EC20488BD9E8????????4885C0"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C2408574883EC20488BD9E8????????4885C0");

	const ::protection::addresses::address_t& render_decals = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:44884C24??55534154"),
		::protection::addresses::address_type::pattern,
		"client.dll:44884C24??55534154");

	const ::protection::addresses::address_t& render_game_system = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B0D*????????488B14FA~"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B0D*????????488B14FA~");

	const ::protection::addresses::address_t& render_scope = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488BC453574883EC68488BFA"),
		::protection::addresses::address_type::pattern,
		"client.dll:488BC453574883EC68488BFA");

	const ::protection::addresses::address_t& render_smoke = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:5C24284889442420>E8????????488B5C2460"),
		::protection::addresses::address_type::pattern,
		"client.dll:5C24284889442420>E8????????488B5C2460");

	const ::protection::addresses::address_t& render_view = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4C8BDC53555741554881ECD800000048"),
		::protection::addresses::address_type::pattern,
		"client.dll:4C8BDC53555741554881ECD800000048");

	const ::protection::addresses::address_t& resource_system_load = ADDRESS_IMPL(
		::protection::addresses::hash("resourcesystem.dll:48895C24??48896C24??48897424??574883EC??488B01"),
		::protection::addresses::address_type::pattern,
		"resourcesystem.dll:48895C24??48896C24??48897424??574883EC??488B01");

	const ::protection::addresses::address_t& resource_system_precache = ADDRESS_IMPL(
		::protection::addresses::hash("resourcesystem.dll:405355574881EC80000000"),
		::protection::addresses::address_type::pattern,
		"resourcesystem.dll:405355574881EC80000000");

	const ::protection::addresses::address_t& serialize_move_crc = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C24??5556574883EC30498BC0488BFA488BF1488B09F6C103"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C24??5556574883EC30498BC0488BFA488BF1488B09F6C103");

	const ::protection::addresses::address_t& service_read = ADDRESS_IMPL(
		::protection::addresses::hash("filesystem_stdio.dll:00488907488D05*????????488987E0000000~"),
		::protection::addresses::address_type::pattern,
		"filesystem_stdio.dll:00488907488D05*????????488987E0000000~");

	const ::protection::addresses::address_t& set_info = ADDRESS_IMPL(
		::protection::addresses::hash("engine2.dll:40554157488D6C24??4881EC????????4533FF"),
		::protection::addresses::address_type::pattern,
		"engine2.dll:40554157488D6C24??4881EC????????4533FF");

	const ::protection::addresses::address_t& set_player_model = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488D15????????488BCB>E8????????488BD7488BCB"),
		::protection::addresses::address_type::pattern,
		"client.dll:488D15????????488BCB>E8????????488BD7488BCB");

	const ::protection::addresses::address_t& set_shader_param = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:BA7E990DEB488BCB660F7F45F0>E8????????F30F104DD0"),
		::protection::addresses::address_type::pattern,
		"client.dll:BA7E990DEB488BCB660F7F45F0>E8????????F30F104DD0");

	const ::protection::addresses::address_t& set_view_angles = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:85D275??486381"),
		::protection::addresses::address_type::pattern,
		"client.dll:85D275??486381");

	const ::protection::addresses::address_t& set_voice_data = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C2410488974241848897C24205541564157488DAC24????????B860100000"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C2410488974241848897C24205541564157488DAC24????????B860100000");

	const ::protection::addresses::address_t& simulation_player = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4C3905*????????400F94C575??488D4B50"),
		::protection::addresses::address_type::pattern,
		"client.dll:4C3905*????????400F94C575??488D4B50");

	const ::protection::addresses::address_t& sort_primitives = ADDRESS_IMPL(
		::protection::addresses::hash("scenesystem.dll:4585C90F84????????5556574883EC30"),
		::protection::addresses::address_type::pattern,
		"scenesystem.dll:4585C90F84????????5556574883EC30");

	const ::protection::addresses::address_t& play_sound = ADDRESS_IMPL(
		::protection::addresses::hash("soundsystem.dll:4C8BDC55415541564157"),
		::protection::addresses::address_type::pattern,
		"soundsystem.dll:4C8BDC55415541564157");

	const ::protection::addresses::address_t& string_copy = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????0F104588"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????0F104588");

	const ::protection::addresses::address_t& subtick_move_alloc = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488B54CA088D4101894708EB16488B0F>E8????????488BD0488BCF"),
		::protection::addresses::address_type::pattern,
		"client.dll:488B54CA088D4101894708EB16488B0F>E8????????488BD0488BCF");

	const ::protection::addresses::address_t& swap_chain_storage = ADDRESS_IMPL(
		::protection::addresses::hash("rendersystemdx11.dll:48892D*????????660F7F05????????FF15????????488D0D"),
		::protection::addresses::address_type::pattern,
		"rendersystemdx11.dll:48892D*????????660F7F05????????FF15????????488D0D");

	const ::protection::addresses::address_t& trace_bullet = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:40535741564883EC508B8424"),
		::protection::addresses::address_type::pattern,
		"client.dll:40535741564883EC508B8424");

	const ::protection::addresses::address_t& trace_bullet_data_init = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C240848896C2410488974241857415641574883EC40F20F1002"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C240848896C2410488974241857415641574883EC40F20F1002");

	const ::protection::addresses::address_t& trace_bullet_free = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4055415541574883EC304C8B3D????????4533ED488BE9"),
		::protection::addresses::address_type::pattern,
		"client.dll:4055415541574883EC304C8B3D????????4533ED488BE9");

	const ::protection::addresses::address_t& trace_bullet_update = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C240848896C24104889742418574881EC80000000488BE90F29742470488BCA498BF9"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C240848896C24104889742418574881EC80000000488BE90F29742470488BCA498BF9");

	const ::protection::addresses::address_t& trace_filter_init = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C24??48897424??574883EC??0FB641??33FF24"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C24??48897424??574883EC??0FB641??33FF24");

	const ::protection::addresses::address_t& trace_filter_set_collision = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:000041B800010000>E8????????4C397F38"),
		::protection::addresses::address_type::pattern,
		"client.dll:000041B800010000>E8????????4C397F38");

	const ::protection::addresses::address_t& trace_hull = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48897424185557415441554156488DAC24????????4881ECA00100004C8BB5"),
		::protection::addresses::address_type::pattern,
		"client.dll:48897424185557415441554156488DAC24????????4881ECA00100004C8BB5");

	const ::protection::addresses::address_t& trace_ray = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895424??48894C24??55535657415441564157488DAC24????????B8"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895424??48894C24??55535657415441564157488DAC24????????B8");

	const ::protection::addresses::address_t& trace_ray_entity = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4C89442418488954241048894C240855535657415541564157488DAC24"),
		::protection::addresses::address_type::pattern,
		"client.dll:4C89442418488954241048894C240855535657415541564157488DAC24");

	const ::protection::addresses::address_t& update_fov_sensitivity = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48896C24104889742418574883EC30488BB9????????488BF1488BCF48895C2440"),
		::protection::addresses::address_type::pattern,
		"client.dll:48896C24104889742418574883EC30488BB9????????488BF1488BCF48895C2440");

	const ::protection::addresses::address_t& utl_vector_push = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????4C8BD0458B4A10"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????4C8BD0458B4A10");

	const ::protection::addresses::address_t& view_matrix = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488D0D*????????48C1E006"),
		::protection::addresses::address_type::pattern,
		"client.dll:488D0D*????????48C1E006");

	const ::protection::addresses::address_t& viewmodel_update_mesh = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C242055488D6C24A94881EC????????80B9????????00"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C242055488D6C24A94881EC????????80B9????????00");

	const ::protection::addresses::address_t& weapon_calculate_spread = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:28F3440F11442420>E8????????488D85B0000000"),
		::protection::addresses::address_type::pattern,
		"client.dll:28F3440F11442420>E8????????488D85B0000000");

	const ::protection::addresses::address_t& weapon_get_entity_index = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488D54243C498BCE>E8????????8B4C243C814E1000040000894E68"),
		::protection::addresses::address_type::pattern,
		"client.dll:488D54243C498BCE>E8????????8B4C243C814E1000040000894E68");

	const ::protection::addresses::address_t& weapon_get_model_path = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C2410564883EC20488B1D????????"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C2410564883EC20488B1D????????");

	const ::protection::addresses::address_t& weapon_get_recoil_offset = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????488D44243C"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????488D44243C");

	const ::protection::addresses::address_t& weapon_get_viewmodel = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:40534883EC20488BD9E8????????4883BB8803000000"),
		::protection::addresses::address_type::pattern,
		"client.dll:40534883EC20488BD9E8????????4883BB8803000000");

	const ::protection::addresses::address_t& weapon_recoil_data = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:488D0D*????????488D8424????????41B801000000"),
		::protection::addresses::address_type::pattern,
		"client.dll:488D0D*????????488D8424????????41B801000000");

	const ::protection::addresses::address_t& weapon_set_mesh_group_mask = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C24??48897424??574883EC??488D99????????488B71"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C24??48897424??574883EC??488D99????????488B71");

	const ::protection::addresses::address_t& weapon_update_accuracy = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:405741564883EC??488BF9E8????????4C8BF04885C00F84"),
		::protection::addresses::address_type::pattern,
		"client.dll:405741564883EC??488BF9E8????????4C8BF04885C00F84");

	const ::protection::addresses::address_t& weapon_update_composite_material = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C241048896C2418488974242057415641574883EC20440FB6F2488BF9"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C241048896C2418488974242057415641574883EC20440FB6F2488BF9");

	const ::protection::addresses::address_t& weapon_update_mesh = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C242055488D6C24A94881EC????????80B9????????00"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C242055488D6C24A94881EC????????80B9????????00");

	const ::protection::addresses::address_t& weapon_update_skin = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C241048896C2418488974242057415641574883EC40488BEA488BF1488D542460E8????????488B4610"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C241048896C2418488974242057415641574883EC40488BEA488BF1488D542460E8????????488B4610");

	const ::protection::addresses::address_t& agent_set_model = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:40534883EC??488BD94C8BC2488B0D????????488D5424"),
		::protection::addresses::address_type::pattern,
		"client.dll:40534883EC??488BD94C8BC2488B0D????????488D5424");

	const ::protection::addresses::address_t& build_modern_skin = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4885C90F84????????488BC448895010"),
		::protection::addresses::address_type::pattern,
		"client.dll:4885C90F84????????488BC448895010");

	const ::protection::addresses::address_t& clear_hud_weapon = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:>E8????????8BF8C68424"),
		::protection::addresses::address_type::pattern,
		"client.dll:>E8????????8BF8C68424");

	const ::protection::addresses::address_t& knife_update_subclass = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4C8BDC534881EC????????488B41"),
		::protection::addresses::address_type::pattern,
		"client.dll:4C8BDC534881EC????????488B41");

	const ::protection::addresses::address_t& release_composite_materials = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C241048896C2418488974242057415641574883EC20440FB6F2488BF9E8????????4533FF488BF0"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C241048896C2418488974242057415641574883EC20440FB6F2488BF9E8????????4533FF488BF0");

	const ::protection::addresses::address_t& set_postprocess_vec = ADDRESS_IMPL(
		::protection::addresses::hash("engine2.dll:>E8????????440F289424"),
		::protection::addresses::address_type::pattern,
		"engine2.dll:>E8????????440F289424");

	const ::protection::addresses::address_t& set_shader_param_i = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48896C24??48897424??574883EC20660F6ECA418BF0"),
		::protection::addresses::address_type::pattern,
		"client.dll:48896C24??48897424??574883EC20660F6ECA418BF0");

	const ::protection::addresses::address_t& setup_fog = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C24??48896C24??48897424??48894C24??5741544155415641574883EC20486302"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C24??48896C24??48897424??48894C24??5741544155415641574883EC20486302");

	const ::protection::addresses::address_t& vac_inventory_response_dispatcher = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C241848897C242055488D6C24D04881EC????????488BF933D2488B0D????????"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C241848897C242055488D6C24D04881EC????????488BF933D2488B0D????????");

	const ::protection::addresses::address_t& vac_scan_interface_pointers_crc = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4053415541574883EC??4889AC24800000004C8BF948897424480F3148C1E2??"),
		::protection::addresses::address_type::pattern,
		"client.dll:4053415541574883EC??4889AC24800000004C8BF948897424480F3148C1E2??");

	const ::protection::addresses::address_t& vac_build_telemetry = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:44884C24204C89442418488954241048894C2408B8????????E8????????482BE0"),
		::protection::addresses::address_type::pattern,
		"client.dll:44884C24204C89442418488954241048894C2408B8????????E8????????482BE0");

	const ::protection::addresses::address_t& vac_send_dll_status = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48894C24084881EC????????488D8C24E0000000E8????????4533C94533C033D2"),
		::protection::addresses::address_type::pattern,
		"client.dll:48894C24084881EC????????488D8C24E0000000E8????????4533C94533C033D2");

	const ::protection::addresses::address_t& vac_exception_handler = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:41564881EC????????4C8BF14885C90F84????????488B09448B014181F8????????"),
		::protection::addresses::address_type::pattern,
		"client.dll:41564881EC????????4C8BF14885C90F84????????488B09448B014181F8????????");

	const ::protection::addresses::address_t& vac_register_veh_handler = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4883EC??48833D??????????75??488D15????????B9????????FF15????????"),
		::protection::addresses::address_type::pattern,
		"client.dll:4883EC??48833D??????????75??488D15????????B9????????FF15????????");

	const ::protection::addresses::address_t& vac_collect_thread_diagnostics = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C240848896C2410488974241848897C242041564881EC????????8BEA488BF1"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C240848896C2410488974241848897C242041564881EC????????8BEA488BF1");

	const ::protection::addresses::address_t& vac_dump_veh_chain = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:44894424185341574883EC??33DB4C8BFA4885D274??488B5A08488B0348394308"),
		::protection::addresses::address_type::pattern,
		"client.dll:44894424185341574883EC??33DB4C8BFA4885D274??488B5A08488B0348394308");

	const ::protection::addresses::address_t& vac_serialize_stack_frames = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4883EC??8B05????????83F8??76??B8????????EB??85C00F8E????????48896C2468"),
		::protection::addresses::address_type::pattern,
		"client.dll:4883EC??8B05????????83F8??76??B8????????EB??85C00F8E????????48896C2468");

	const ::protection::addresses::address_t& vac_serialize_debug_monitor = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:4883EC??48895C245048896C246048897424684C896424384C896C24304C8BE9"),
		::protection::addresses::address_type::pattern,
		"client.dll:4883EC??48895C245048896C246048897424684C896424384C896C24304C8BE9");

	const ::protection::addresses::address_t& vac_send_extra_userdata_164 = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C2408488974241048897C24184C896424205541564157488D6C24B94881EC????????448BF94963D9488B0D????????"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C2408488974241048897C24184C896424205541564157488D6C24B94881EC????????448BF94963D9488B0D????????");

	const ::protection::addresses::address_t& vac_collect_thread_info = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48894C24084881EC????????48C7442438????????48C7442430????????FF15????????"),
		::protection::addresses::address_type::pattern,
		"client.dll:48894C24084881EC????????48C7442438????????48C7442430????????FF15????????");

	const ::protection::addresses::address_t& vac_verification_monitor_init = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48894C24084883EC??48833D??????????75??E8????????90488B4C2440E8????????"),
		::protection::addresses::address_type::pattern,
		"client.dll:48894C24084883EC??48833D??????????75??E8????????90488B4C2440E8????????");

	const ::protection::addresses::address_t& vac_module_range_cache_check = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C2410488974241857415641574883EC??488BF933DB488BF28BCB8B9700050000"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C2410488974241857415641574883EC??488BF933DB488BF28BCB8B9700050000");

	const ::protection::addresses::address_t& vac_monitor_field_access = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:405341574883EC??4889742458488BF148897C2460498BF84C897424304C63F2"),
		::protection::addresses::address_type::pattern,
		"client.dll:405341574883EC??4889742458488BF148897C2460498BF84C897424304C63F2");

	const ::protection::addresses::address_t& vac_ret_tracker_rate_limited_send = ADDRESS_IMPL(
		::protection::addresses::hash("client.dll:48895C240848896C2410488974241848897C242041564883EC??418BF14863F9"),
		::protection::addresses::address_type::pattern,
		"client.dll:48895C240848896C2410488974241848897C242041564883EC??418BF14863F9");

} // namespace patterns
