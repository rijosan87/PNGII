#pragma once

#include "ItemTints.h"
#include "MapMarkerCategories.h"
#include "Settings.h"

namespace ColorPresets
{
	enum class Group
	{
		kStatus,
		kItems,
		kMap,
	};

	inline constexpr const char* kStatusKeys[] = { "sNewItem", "sBestInClass", "sQuestItem", "sFavorite", "sHarmfulEffect" };
	inline constexpr const char* kMapBaseKeys[] = { "sMapMarkerLocal", "sMapMarkerWorld" };
	inline constexpr std::size_t kMaxValues = std::size(ItemTints::kCategories) + std::size(ItemTints::kSubs);

	inline std::vector<const char*> KeysFor(Group a_group)
	{
		std::vector<const char*> keys;
		switch (a_group) {
		case Group::kStatus:
			keys.assign(std::begin(kStatusKeys), std::end(kStatusKeys));
			break;
		case Group::kItems:
			for (const auto& category : ItemTints::kCategories) {
				keys.push_back(category.key);
			}
			for (const auto& sub : ItemTints::kSubs) {
				keys.push_back(sub.key);
			}
			break;
		case Group::kMap:
			keys.assign(std::begin(kMapBaseKeys), std::end(kMapBaseKeys));
			for (const auto& category : MapMarkerCategories::kCategories) {
				keys.push_back(category.key);
			}
			break;
		}
		return keys;
	}

	struct Value
	{
		const char* key;
		const char* hex;
	};

	struct Preset
	{
		const char* key;
		Group group;
		std::array<Value, kMaxValues> values{};
	};

	// Keys a preset leaves out get their INI default, so "Default" is the reset.
	inline constexpr Preset kPresets[] = {
		{ "Default", Group::kStatus, {} },
		{ "Default", Group::kItems, {} },
		{ "Default", Group::kMap, {} },
		{ "PaperMap", Group::kMap, { {
			{ "sMapMarkerWorld", "FFF4E0" },
			{ "sMapCities", "FF6B6B" },
			{ "sMapTravel", "66C2FF" },
			{ "sMapDungeons", "C8CDD4" },
			{ "sMapCamps", "FFA040" },
			{ "sMapIndustry", "B4CCEA" },
			{ "sMapLandmarks", "7FE08F" },
			{ "sMapDwellings", "E8DC6A" },
			{ "sMapQuests", "D49BFF" },
			{ "sMapShops", "4FE6D6" },
			{ "sMapLoot", "FFE066" },
			{ "sMapModded", "FF9FD8" },
		} } },
		{ "ItemColored", Group::kItems, { {
			{ "sItemWeapons", "D6DEE8" },
			{ "sItemArmor", "8FB8FF" },
			{ "sItemAmmo", "FFB070" },
			{ "sItemPotions", "FF6F9A" },
			{ "sItemPoisons", "9BE86A" },
			{ "sItemFood", "FFD27A" },
			{ "sItemIngredients", "7FE0A8" },
			{ "sItemBooks", "E8C48F" },
			{ "sItemScrolls", "FFF0A0" },
			{ "sItemSoulGems", "C79BFF" },
			{ "sItemKeys", "F0D060" },
			{ "sItemPotionsHealth", "FF6B6B" },
			{ "sItemPotionsMagicka", "6BA8FF" },
			{ "sItemPotionsStamina", "7FE08F" },
			{ "sItemMiscGold", "FFD84A" },
			{ "sItemMiscGems", "6FE6E0" },
		} } },
		{ "ItemVivid", Group::kItems, { {
			{ "sItemWeapons", "B8C8DC" },
			{ "sItemArmor", "5C9DFF" },
			{ "sItemAmmo", "FF9440" },
			{ "sItemPotions", "FF4545" },
			{ "sItemPoisons", "7CE040" },
			{ "sItemFood", "FFC04A" },
			{ "sItemIngredients", "4FD69A" },
			{ "sItemBooks", "E0A860" },
			{ "sItemScrolls", "FFE060" },
			{ "sItemSoulGems", "B070FF" },
			{ "sItemKeys", "F0C030" },
			{ "sItemWeaponsSwords", "8CC8FF" },
			{ "sItemWeaponsDaggers", "FF7070" },
			{ "sItemWeaponsAxes", "FF9440" },
			{ "sItemWeaponsBlunt", "D8A060" },
			{ "sItemWeaponsBows", "70D860" },
			{ "sItemWeaponsCrossbows", "40C8B0" },
			{ "sItemWeaponsStaves", "C080FF" },
			{ "sItemWeaponsTools", "B8C0C8" },
			{ "sItemArmorShields", "D8A060" },
			{ "sItemArmorHeavy", "7CA0D0" },
			{ "sItemArmorLight", "5CC890" },
			{ "sItemArmorClothing", "E890C0" },
			{ "sItemArmorJewelry", "FFD040" },
			{ "sItemAmmoArrows", "FF9440" },
			{ "sItemAmmoBolts", "40C8B0" },
			{ "sItemPotionsHealth", "FF4545" },
			{ "sItemPotionsMagicka", "4A8CFF" },
			{ "sItemPotionsStamina", "4FD060" },
			{ "sItemPotionsResist", "FFA040" },
			{ "sItemFoodDrinks", "E07090" },
			{ "sItemBooksSpellTomes", "B070FF" },
			{ "sItemBooksNotes", "F0E0B0" },
			{ "sItemSoulGemsEmpty", "C8B8E0" },
			{ "sItemSoulGemsPartial", "C890FF" },
			{ "sItemSoulGemsFilled", "A050FF" },
			{ "sItemMiscGems", "30E0E0" },
			{ "sItemMiscGold", "FFC820" },
			{ "sItemMiscIngots", "A8B8C8" },
			{ "sItemMiscHides", "D09060" },
			{ "sItemMiscArtifacts", "E080FF" },
			{ "sItemMiscLockpicks", "D8D8D8" },
		} } },
	};

	inline const char* ValueFor(const Preset& a_preset, const char* a_key)
	{
		for (const auto& value : a_preset.values) {
			if (value.key && std::string_view(value.key) == a_key) {
				return value.hex;
			}
		}
		return Settings::Default("Colors", a_key);
	}
}
