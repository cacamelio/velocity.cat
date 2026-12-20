#pragma once

union cvvalue_t
{
	bool i1;
	short i16;
	int i32;
	int64_t i64;
	float fl;
	double db;
	const char* sz;
};

class c_convar
{
public:
	const char* m_name; // 0x0000
	const void* m_default_value_ptr; // 0x0008
	const void* m_min_value; // 0x0010
	const void* m_max_value; // 0x0018
	const char* m_description; // 0x0020
	int16_t m_type; // 0x0028
	char _pad_type [0x02]; // 0x002A
	uint32_t m_change_count; // 0x002C
	uint64_t m_flags; // 0x0030
	char _pad_02 [0x20]; // 0x0038
	cvvalue_t m_value; // 0x0058
	cvvalue_t m_default_value; // 0x0060

	template<typename T>
	T get() {
		if constexpr (std::is_same_v<T, bool>)
			return m_value.i1;
		else if constexpr (std::is_same_v<T, short>)
			return m_value.i16;
		else if constexpr (std::is_same_v<T, int>)
			return m_value.i32;
		else if constexpr (std::is_same_v<T, int64_t>)
			return m_value.i64;
		else if constexpr (std::is_same_v<T, float>)
			return m_value.fl;
		else
			return T {};
	}
};

namespace interfaces {

	class c_engine_cvar
	{
	public:
		struct cvar_container_t
		{
			c_convar* m_cvar;		// 0x000
			uint16_t m_generation;	// 0x008
			uint16_t m_next_index;	// 0x00A
			uint32_t m_links;		// 0x00C
		};

		char _pad0 [0x4A]; // 0x0000
		uint16_t m_allocation_count; // 0x004A
		char _pad1 [0x04]; // 0x004C
		cvar_container_t* m_container; // 0x0050
		uint16_t m_head; // 0x0058
		char _pad2 [0x06]; // 0x005A

		[[nodiscard]] c_convar* find (std::uint32_t name_hash);

		bool unlock_all ();
	};

}