#pragma once

namespace MapMarkerCategories
{
	struct Category
	{
		const char* key;
	};

	inline constexpr Category kCategories[] = {
		{ "sMapCities" },
		{ "sMapTravel" },
		{ "sMapDungeons" },
		{ "sMapCamps" },
		{ "sMapIndustry" },
		{ "sMapLandmarks" },
		{ "sMapDwellings" },
		{ "sMapQuests" },
		{ "sMapShops" },
		{ "sMapLoot" },
		{ "sMapModded" },
	};
	inline constexpr int kCount = static_cast<int>(std::size(kCategories));
	inline constexpr int kNone = -1;

	int For(std::uint16_t a_markerType, RE::TESObjectREFR* a_ref);
}
