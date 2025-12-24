#include "SADXModLoader.h"
#include "TlHelp32.h"

// Source - https://stackoverflow.com/a/60982185
// Posted by GuidedHacking
// Retrieved 2025-12-24, License - CC BY-SA 4.0
uintptr_t GetModuleBaseAddress(DWORD procId, const char* modName) {
	uintptr_t modBaseAddr = 0;
	HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, procId);
	if (hSnap != INVALID_HANDLE_VALUE) {
		MODULEENTRY32 modEntry;
		modEntry.dwSize = sizeof(modEntry);
		if (Module32First(hSnap, &modEntry)) {
			do {
				if (!_stricmp(modEntry.szModule, modName)) {
					modBaseAddr = (uintptr_t)modEntry.modBaseAddr;
					break;
				}
			} while (Module32Next(hSnap, &modEntry));
		}
	}
	CloseHandle(hSnap);
	return modBaseAddr;
}

const std::uint8_t* better_tails_AI_index{};
const std::uint32_t** better_tails_tails_grab_task{};

// stolen and modified from https://github.com/Sora-yx/SADX-Better-Tails-AI/blob/7e4cb4d04a62adb8fce4d37dda672b41101e137e/SADX-Better-Tails-AI/patches.cpp#L30
// there isn't really a way for me to rewrite this function to be my own, sorry
void SetAttackSolidColFlags(int pID, bool value) {
	if (!playertwp[pID] || EV_MainThread_ptr || CharacterBossActive || *better_tails_AI_index > 1) {
		return;
	}

	const auto p_data = playertwp[pID];

	if (p_data->cwp && p_data->cwp->nbInfo) {
		for (int i{ 0 }; i < p_data->cwp->nbInfo; ++i) {
			if (value) {
				playertwp[pID]->cwp->info[i].damage |= 0x20u; // set damage on other players
				playertwp[pID]->cwp->info[i].push |= 0x1u; // set push flag on other players
			}
			else {
				playertwp[pID]->cwp->info[i].damage &= ~0x20u; // remove damage on other players
				playertwp[pID]->cwp->info[i].push &= ~0x1u; // remove push flag on other players
			}
		}
	}
}

extern "C" {
	__declspec(dllexport) void __cdecl Init(
		const char* const /*path*/, const HelperFunctions& /*helper_functions*/
	) {
		// find "Better Tails AI" mod base address
		const auto process_id = GetCurrentProcessId();
		const auto better_tails = reinterpret_cast<std::uint8_t*>(
			GetModuleBaseAddress(process_id, "SADX-Better-Tails-AI.dll")
		);

		// calculate its AI Index variable and Tails Grab task varable
		constexpr unsigned off_AI_index{ 0x1109F };
		better_tails_AI_index = better_tails + off_AI_index;
		constexpr unsigned off_tails_grab_task{ 0x11A68 };
		better_tails_tails_grab_task = reinterpret_cast<const std::uint32_t**>(
			better_tails + off_tails_grab_task
		);
	}

	__declspec(dllexport) void __cdecl OnFrame() {
		constexpr int max_players{ 8 };
		// if trying to fast travel, disable collision
		if (*better_tails_tails_grab_task != nullptr) {
			for (int i{ 0 }; i < max_players; ++i) {
				SetAttackSolidColFlags(i, false);
			}
		}
		// else, reenable collision
		else {
			for (int i{ 0 }; i < max_players; ++i) {
				SetAttackSolidColFlags(i, true);
			}
		}
	}

	__declspec(dllexport) ModInfo SADXModInfo{ ModLoaderVer };
}
