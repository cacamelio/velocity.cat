#include <pch/pch.hpp>
#include <utilities/memory/memory.hpp>
#include <utilities/addresses/addresses.hpp>
#include <utilities/hooking/hooking.hpp>
#include <utilities/security/security.hpp>
#include <utilities/logging/logging.hpp>
#include <protection/game_addresses.hpp>
#include "../hooks.hpp"
#include <core/systems/systems.hpp>

namespace hooks {

	bool vac::initialize( )
	{
		if ( !hooking::manager::create( {
			{ &m_analyze_pe_module, &analyze_pe_module, xs( "analyze_pe_module" ), PATTERN (patterns::analyze_pe_module) },
			{ &m_build_diagnostic_response, &build_diagnostic_response, xs( "build_diagnostic_response" ), PATTERN (patterns::build_diagnostic_response) },
			{ &m_string_copy, &string_copy, xs( "string_copy" ), PATTERN (patterns::string_copy) }
			} ) )
		{
			return false;
		}

		const auto create_optional = [ ]( hooking::jmp& hook, void* detour, const char* name, const std::uintptr_t address )
		{
			if ( !address )
			{
				logging::console::print( xs( "skipping unavailable vac hook: {}" ), name );
				return;
			}

			if ( !hooking::manager::create( { { &hook, detour, name, address } } ) )
			{
				logging::console::print( xs( "failed to initialize vac hook: {}" ), name );
			}
		};

		create_optional( m_inventory_response_dispatcher, reinterpret_cast< void* >( &inventory_response_dispatcher ), xs( "vac_inventory_response_dispatcher" ), PATTERN (patterns::vac_inventory_response_dispatcher) );
		create_optional( m_scan_interface_pointers_crc, reinterpret_cast< void* >( &scan_interface_pointers_crc ), xs( "vac_scan_interface_pointers_crc" ), PATTERN (patterns::vac_scan_interface_pointers_crc) );
		create_optional( m_build_telemetry, reinterpret_cast< void* >( &build_telemetry ), xs( "vac_build_telemetry" ), PATTERN (patterns::vac_build_telemetry) );
		create_optional( m_send_dll_status, reinterpret_cast< void* >( &send_dll_status ), xs( "vac_send_dll_status" ), PATTERN (patterns::vac_send_dll_status) );
		create_optional( m_exception_handler, reinterpret_cast< void* >( &exception_handler ), xs( "vac_exception_handler" ), PATTERN (patterns::vac_exception_handler) );
		create_optional( m_register_veh_handler, reinterpret_cast< void* >( &register_veh_handler ), xs( "vac_register_veh_handler" ), PATTERN (patterns::vac_register_veh_handler) );
		create_optional( m_collect_thread_diagnostics, reinterpret_cast< void* >( &collect_thread_diagnostics ), xs( "vac_collect_thread_diagnostics" ), PATTERN (patterns::vac_collect_thread_diagnostics) );
		create_optional( m_dump_veh_chain, reinterpret_cast< void* >( &dump_veh_chain ), xs( "vac_dump_veh_chain" ), PATTERN (patterns::vac_dump_veh_chain) );
		create_optional( m_serialize_stack_frames, reinterpret_cast< void* >( &serialize_stack_frames ), xs( "vac_serialize_stack_frames" ), PATTERN (patterns::vac_serialize_stack_frames) );
		create_optional( m_serialize_debug_monitor, reinterpret_cast< void* >( &serialize_debug_monitor ), xs( "vac_serialize_debug_monitor" ), PATTERN (patterns::vac_serialize_debug_monitor) );
		create_optional( m_send_extra_userdata_164, reinterpret_cast< void* >( &send_extra_userdata_164 ), xs( "vac_send_extra_userdata_164" ), PATTERN (patterns::vac_send_extra_userdata_164) );
		create_optional( m_collect_thread_info, reinterpret_cast< void* >( &collect_thread_info ), xs( "vac_collect_thread_info" ), PATTERN (patterns::vac_collect_thread_info) );
		create_optional( m_verification_monitor_init, reinterpret_cast< void* >( &verification_monitor_init ), xs( "vac_verification_monitor_init" ), PATTERN (patterns::vac_verification_monitor_init) );
		create_optional( m_module_range_cache_check, reinterpret_cast< void* >( &module_range_cache_check ), xs( "vac_module_range_cache_check" ), PATTERN (patterns::vac_module_range_cache_check) );
		create_optional( m_monitor_field_access, reinterpret_cast< void* >( &monitor_field_access ), xs( "vac_monitor_field_access" ), PATTERN (patterns::vac_monitor_field_access) );
		create_optional( m_ret_tracker_rate_limited_send, reinterpret_cast< void* >( &ret_tracker_rate_limited_send ), xs( "vac_ret_tracker_rate_limited_send" ), PATTERN (patterns::vac_ret_tracker_rate_limited_send) );

		const auto main_module = GetModuleHandleW( nullptr );
		const auto bsecure_export = main_module ? reinterpret_cast< std::uintptr_t >( GetProcAddress( main_module, xs( "BSecureAllowed" ) ) ) : 0;
		create_optional( m_bsecure_allowed, reinterpret_cast< void* >( &bsecure_allowed ), xs( "cs2_bs_secure_allowed" ), bsecure_export );

		logging::console::print( xs( "vac hooks initialized" ) );
		return true;
	}

	void vac::shutdown( )
	{
		m_analyze_pe_module.reset( );
		m_build_diagnostic_response.reset( );
		m_string_copy.reset( );
		m_inventory_response_dispatcher.reset( );
		m_scan_interface_pointers_crc.reset( );
		m_build_telemetry.reset( );
		m_send_dll_status.reset( );
		m_exception_handler.reset( );
		m_register_veh_handler.reset( );
		m_collect_thread_diagnostics.reset( );
		m_dump_veh_chain.reset( );
		m_serialize_stack_frames.reset( );
		m_serialize_debug_monitor.reset( );
		m_send_extra_userdata_164.reset( );
		m_collect_thread_info.reset( );
		m_verification_monitor_init.reset( );
		m_module_range_cache_check.reset( );
		m_monitor_field_access.reset( );
		m_ret_tracker_rate_limited_send.reset( );
		m_bsecure_allowed.reset( );
	}

	static auto make_gradient_label (const char* text, std::uint8_t sr, std::uint8_t sg, std::uint8_t sb, std::uint8_t er, std::uint8_t eg, std::uint8_t eb) -> std::string {
		const auto len = std::strlen (text);
		if (len == 0)
			return {};

		std::string result {};
		result.reserve (len * 40);

		for (auto i = 0ull; i < len; ++i) {
			const auto t = len > 1 ? static_cast<float>(i) / static_cast<float>(len - 1) : 0.0f;
			const auto r = static_cast<std::uint8_t>(sr + (er - sr) * t);
			const auto g = static_cast<std::uint8_t>(sg + (eg - sg) * t);
			const auto b = static_cast<std::uint8_t>(sb + (eb - sb) * t);

			char tag [48];
			std::snprintf (tag, sizeof (tag), "<font color='#%02X%02X%02X'>%c</font>", r, g, b, text [i]);
			result += tag;
		}

		return result;
	}

	static void chat_print (const char* label_text, std::uint8_t sr, std::uint8_t sg, std::uint8_t sb,
												 std::uint8_t er, std::uint8_t eg, std::uint8_t eb,
												 const char* msg) {

		const auto local = systems::g_local.get ();
		if (!local.is_valid() || !local.is_alive || systems::g_local.is_in_cinematic () || !local.pawn) {
			return;
		}

		const auto hud_element = memory::call<std::uintptr_t> (PATTERN (patterns::find_hud_element), xs ("CCSGO_HudVoiceStatus"));
		if (!hud_element)
			return;

		const auto voice = hud_element - 32;
		const auto label = make_gradient_label (label_text, sr, sg, sb, er, eg, eb);

		char buf [1024];
		std::snprintf (buf, sizeof (buf), "%s <font color='#CCCCCC'>- %s</font>", label.c_str (), msg);

		std::uint8_t flags [2] {1, 0};
		memory::call<void> (PATTERN (patterns::set_voice_data), voice, buf, 0xFFFFFFFF, flags);
	}

	std::uint8_t __fastcall vac::analyze_pe_module( std::uintptr_t module_base, std::uintptr_t out_info, char calculate_hash )
	{
		const auto result = m_analyze_pe_module.call<std::uint8_t>( module_base, out_info, calculate_hash );
		if ( !result || !calculate_hash )
		{
			return result;
		}

		auto cached = security::integrity::get( module_base );
		if ( !cached || !cached->valid )
		{
			const auto real_crc = memory::read<std::uint32_t>( out_info + 12 );
			security::integrity::record( module_base, real_crc );
			cached = security::integrity::get( module_base );
		}

		if ( cached && cached->valid )
		{
			const auto vac_crc = memory::read<std::uint32_t>( out_info + 12 );

			logging::console::print( xs( "module hash check: base=0x{:X} vac_crc=0x{:08X} cached_crc=0x{:08X} {} [vac]" ), module_base, vac_crc, cached->crc32, ( vac_crc != cached->crc32 ) ? xs( "mismatch - fixing" ) : xs( "ok" ) );

			chat_print ("vac", 0xFF, 0x4C, 0x4C, 0xFF, 0xA0, 0x00,
			std::format ("is sniffing hashes: base=0x{:X} got=0x{:08X} real=0x{:08X} {}",
						module_base, vac_crc, cached->crc32,
						(vac_crc != cached->crc32) ? "lying piece of shit, patched" : "matches, letting it go").c_str ());


			memory::write( out_info + 12, cached->crc32 );
		}

		return result;
	}

	void __fastcall vac::build_diagnostic_response( std::intptr_t request, DWORD thread_id )
	{
		const auto diag_count = memory::read<int>( request + 72 );
		const auto diag_array = memory::read<std::uintptr_t>( request + 80 );

		for ( auto i = 0; i < diag_count; i++ )
		{
			const auto diag = memory::read<std::uintptr_t>( diag_array + 8 * static_cast< std::size_t >( i ) + 8 );
			const auto type = memory::read<int>( diag + 68 );

			if ( type == 28 )
			{
				const auto address = memory::read<void*>( diag + 48 );
				const auto size = memory::read<std::uint32_t>( diag + 64 );

				if ( security::regions::is_protected( address, size ) )
				{
					// Zero both the address and the length. The original handler copies
					// `size` bytes from `address`; nulling only the pointer would make it
					// memcpy from null when it processes this entry.
					memory::write<void*>( diag + 48, nullptr );
					memory::write<std::uint32_t>( diag + 64, 0 );
					logging::console::print( xs( "tried to dump memory at: 0x{:X} size {} [vac]" ), reinterpret_cast< std::uintptr_t >( address ), size );
					chat_print ("vac", 0xFF, 0x4C, 0x4C, 0xFF, 0xA0, 0x00,
					std::format ("tried to dump our memory at 0x{:X} ({} bytes) - blocked",
								reinterpret_cast<std::uintptr_t>(address), size).c_str ());
				}
			}
			else if ( type == 29 )
			{
				auto module_str_ptr = memory::read<std::uintptr_t>( diag + 24 ) & ~3ull;
				if ( memory::read<std::uintptr_t>( module_str_ptr + 24 ) > 0xf )
				{
					module_str_ptr = memory::read<std::uintptr_t>( module_str_ptr );
				}

				auto function_str_ptr = memory::read<std::uintptr_t>( diag + 32 ) & ~3ull;
				if ( memory::read<std::uintptr_t>( function_str_ptr + 24 ) > 0xf )
				{
					function_str_ptr = memory::read<std::uintptr_t>( function_str_ptr );
				}

				const auto module_name = reinterpret_cast< const char* >( module_str_ptr );
				const auto func_name = reinterpret_cast< const char* >( function_str_ptr );

				chat_print ("vac", 0xFF, 0x4C, 0x4C, 0xFF, 0xA0, 0x00,
				std::format ("being nosy about {}!{} - noted",
							module_name ? module_name : "null", func_name ? func_name : "null").c_str ());

				logging::console::print( xs( "checked a function: {}!{} [vac]" ), module_name ? module_name : "null", func_name ? func_name : "null" );
			}
		}

		m_build_diagnostic_response.call<void>( request, thread_id );
	}

	std::intptr_t __fastcall vac::string_copy( void* dest, const void* src, std::uintptr_t size )
	{
		const auto src_addr = reinterpret_cast< std::uintptr_t >( src );

		if ( !src || !size || size > 0x100000 )
		{
			return m_string_copy.call<std::intptr_t>( dest, src, size );
		}

		std::vector<std::uint8_t> clean( size );
		std::memcpy( clean.data( ), src, size );

		if ( security::prologues::copy_original( src_addr, size, clean.data( ) ) )
		{
			logging::console::print( xs( "spoofed function bytes at 0x{:X} size {} [vac]" ), src_addr, size );
			return m_string_copy.call<std::intptr_t>( dest, clean.data( ), size );
		}

		return m_string_copy.call<std::intptr_t>( dest, src, size );
	}

#define VAC_FORWARD_IMPL( name ) \
	std::uintptr_t __fastcall vac::name( std::uintptr_t a1, std::uintptr_t a2, std::uintptr_t a3, std::uintptr_t a4 ) \
	{ \
		return m_##name.call<std::uintptr_t>( a1, a2, a3, a4 ); \
	}

	VAC_FORWARD_IMPL( inventory_response_dispatcher )
	VAC_FORWARD_IMPL( scan_interface_pointers_crc )
	VAC_FORWARD_IMPL( build_telemetry )
	VAC_FORWARD_IMPL( send_dll_status )
	VAC_FORWARD_IMPL( register_veh_handler )
	VAC_FORWARD_IMPL( collect_thread_diagnostics )
	VAC_FORWARD_IMPL( dump_veh_chain )
	VAC_FORWARD_IMPL( serialize_stack_frames )
	VAC_FORWARD_IMPL( serialize_debug_monitor )
	VAC_FORWARD_IMPL( send_extra_userdata_164 )
	VAC_FORWARD_IMPL( collect_thread_info )
	VAC_FORWARD_IMPL( verification_monitor_init )
	VAC_FORWARD_IMPL( module_range_cache_check )

#undef VAC_FORWARD_IMPL

	std::uintptr_t __fastcall vac::exception_handler( EXCEPTION_POINTERS* exception_info )
	{
		if ( exception_info && exception_info->ExceptionRecord )
		{
			const auto address = reinterpret_cast< std::uintptr_t >( exception_info->ExceptionRecord->ExceptionAddress );
			if ( security::regions::is_protected( reinterpret_cast< void* >( address ), 1 ) )
			{
				return EXCEPTION_CONTINUE_SEARCH;
			}

			const auto code = exception_info->ExceptionRecord->ExceptionCode;
			if ( ( code == EXCEPTION_ACCESS_VIOLATION || code == EXCEPTION_SINGLE_STEP ) && exception_info->ExceptionRecord->NumberParameters > 1 )
			{
				const auto fault_address = exception_info->ExceptionRecord->ExceptionInformation[ 1 ];
				if ( security::regions::is_protected( reinterpret_cast< void* >( fault_address ), 1 ) )
				{
					return EXCEPTION_CONTINUE_SEARCH;
				}
			}
		}

		return m_exception_handler.call<std::uintptr_t>( exception_info );
	}

	std::uintptr_t __fastcall vac::monitor_field_access( std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uintptr_t )
	{
		// Field-access reports are optional event telemetry. Returning cleanly
		// looks like "no event" instead of sending an empty/blocks response.
		return 0;
	}

	std::uintptr_t __fastcall vac::ret_tracker_rate_limited_send( std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uintptr_t )
	{
		return 0;
	}

	std::uintptr_t __fastcall vac::bsecure_allowed( std::uintptr_t, std::uintptr_t, std::uintptr_t )
	{
		// VAC's CDllVerificationMonitor treats pfnBSecureAllowed(0, 0, 0) == 0
		// as "unsigned module present". Report a plausible secure/allowed state
		// instead of the real failure caused by our loaded module.
		return 1;
	}

} // namespace hooks