#include "MapMarkerCategories.h"
#include "IconRules.h"

namespace MapMarkerCategories
{
	namespace
	{
		enum Index : int
		{
			kCities,
			kTravel,
			kDungeons,
			kCamps,
			kIndustry,
			kLandmarks,
			kDwellings,
			kQuests,
			kShops,
			kLoot,
			kModded,
		};
		static_assert(kModded + 1 == kCount, "Index must match kCategories");

		int ForType(RE::MARKER_TYPE a_type)
		{
			using T = RE::MARKER_TYPE;
			switch (a_type) {
			case T::kCity:
			case T::kTown:
			case T::kSettlement:
			case T::kRiftenCastle:    case T::kRiftenCapitol:
			case T::kWindhelmCastle:  case T::kWindhelmCapitol:
			case T::kWhiterunCastle:  case T::kWhiterunCapitol:
			case T::kSolitudeCastle:  case T::kSolitudeCapitol:
			case T::kMarkarthCastle:  case T::kMarkarthCapitol:
			case T::kWinterholdCastle:case T::kWinterholdCapitol:
			case T::kMorthalCastle:   case T::kMorthalCapitol:
			case T::kFalkreathCastle: case T::kFalkreathCapitol:
			case T::kDawnstarCastle:  case T::kDawnstarCapitol:
			case T::kDLC02RavenRock:
				return kCities;

			case T::kStable:
			case T::kDocks:
			case T::kFarm:
			case T::kLighthouse:
			case T::kImperialTower:
			case T::kDLC02ToSkyrim:
			case T::kDLC02ToSolstheim:
				return kTravel;

			case T::kCave:
			case T::kNordicRuin:
			case T::kDwemerRuin:
			case T::kFort:
			case T::kShipwreck:
			case T::kDragonLair:
			case T::kGrove:
			case T::kDLC02MiraakTemple:
			case T::kDLC02CastleKarstaag:
				return kDungeons;

			case T::kCamp:
			case T::kImperialCamp:
			case T::kStormcloakCamp:
			case T::kGiantCamp:
			case T::kOrcStronghold:
				return kCamps;

			case T::kMine:
			case T::kWoodMill:
			case T::kWheatMill:
			case T::kSmelter:
				return kIndustry;

			case T::kLandmark:
			case T::kDoomstone:
			case T::kAltar:
			case T::kShrine:
			case T::kRock:
			case T::kClearing:
			case T::kPass:
			case T::kDLC02StandingStone:
			case T::kDLC02TelvanniTower:
				return kLandmarks;

			case T::kShack:
			case T::kNordicTower:
			case T::kNordicDwelling:
				return kDwellings;

			case T::kQuestTarget:
			case T::kMultipleQuestTarget:
			case T::kPlayerSet:
				return kQuests;

			default:
				if (static_cast<std::uint16_t>(a_type) > static_cast<std::uint16_t>(T::kYouAreHere)) {
					return kModded;
				}
				return kNone;
			}
		}

		struct IconRule
		{
			std::string_view keyword;
			int category;
		};

		constexpr IconRule kIconRules[] = {
			{ "jewel", kLoot },
			{ "book", kLoot },
			{ "graveyard", kLoot },
			{ "battle", kLoot },

			{ "alchemist", kShops },
			{ "smith", kShops },
			{ "tailor", kShops },
			{ "fletcher", kShops },
			{ "warehouse", kShops },
			{ "caravan", kShops },
			{ "bank", kShops },
			{ "fence", kShops },
			{ "store", kShops },
			{ "vendor", kShops },

			{ "darkbrotherhood", kQuests },
			{ "companions", kQuests },
			{ "penitusoculatus", kQuests },
			{ "eastempire", kQuests },
			{ "bardscollege", kQuests },
			{ "thieves", kQuests },
			{ "nightingale", kQuests },
			{ "vigilants", kQuests },
			{ "thalmor", kQuests },
			{ "magetower", kQuests },
			{ "mage", kQuests },
			{ "akaviritemple", kQuests },
			{ "fortdawnguard", kQuests },

			{ "soulcairnruins", kDungeons },
			{ "animalden", kDungeons },
			{ "crypt", kDungeons },
			{ "mineshaft", kDungeons },
			{ "jail", kDungeons },
			{ "falmerhive", kDungeons },
			{ "glacialcave", kDungeons },
			{ "shipwreck", kDungeons },
			{ "dwemerlift", kDungeons },
			{ "coven", kDungeons },
			{ "rootdungeon", kDungeons },
			{ "ruin", kDungeons },
			{ "cave", kDungeons },
			{ "barrow", kDungeons },

			{ "mine", kIndustry },
			{ "mill", kIndustry },
			{ "smelter", kIndustry },
			{ "oven", kIndustry },

			{ "minotaurcamp", kCamps },
			{ "reachtribe", kCamps },
			{ "riekling", kCamps },
			{ "corsairs", kCamps },
			{ "pirates", kCamps },
			{ "camp", kCamps },

			{ "tavern", kTravel },
			{ "bordercrossing", kTravel },
			{ "checkpoint", kTravel },
			{ "travelicon", kTravel },
			{ "dock", kTravel },
			{ "stable", kTravel },
			{ "lighthouse", kTravel },

			{ "castle", kCities },
			{ "palace", kCities },
			{ "city", kCities },
			{ "town", kCities },
			{ "settlement", kCities },
			{ "stronghold", kCities },
			{ "manor", kCities },

			{ "throatoftheworld", kLandmarks },
			{ "highhrothgar", kLandmarks },
			{ "soulcairn", kLandmarks },
			{ "obliviongate", kLandmarks },
			{ "grove", kLandmarks },
			{ "clearing", kLandmarks },
			{ "volcano", kLandmarks },
			{ "oasis", kLandmarks },
			{ "island", kLandmarks },
			{ "peak", kLandmarks },
			{ "shrine", kLandmarks },
			{ "altar", kLandmarks },
			{ "tower", kLandmarks },

			{ "shack", kDwellings },
			{ "farm", kDwellings },
			{ "dwelling", kDwellings },
		};

		int ForIconName(std::string_view a_name)
		{
			if (a_name.empty()) {
				return kModded;
			}
			for (const auto& rule : kIconRules) {
				if (a_name.find(rule.keyword) != std::string_view::npos) {
					return rule.category;
				}
			}
			return kModded;
		}
	}

	namespace
	{
		constexpr std::string_view kShopWords[] = {
			"shop", "tavern", "market", "smith", "trader", "merchant",
		};

		std::string RefEditorID(RE::TESObjectREFR* a_ref)
		{
			using GetFormEditorID_t = const char* (*)(std::uint32_t);
			static const auto tweaks = GetModuleHandleW(L"po3_Tweaks.dll");
			static const auto lookup = reinterpret_cast<GetFormEditorID_t>(tweaks ? GetProcAddress(tweaks, "GetFormEditorID") : nullptr);
			if (!lookup) {
				return {};
			}
			const char* editorID = lookup(a_ref->GetFormID());
			return editorID ? editorID : "";
		}

		bool IsShopByEditorID(RE::TESObjectREFR* a_ref)
		{
			if (!a_ref) {
				return false;
			}
			std::string editorID = RefEditorID(a_ref);
			std::ranges::transform(editorID, editorID.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
			for (const auto word : kShopWords) {
				if (editorID.find(word) != std::string::npos) {
					return true;
				}
			}
			return false;
		}
	}

	int For(std::uint16_t a_markerType, RE::TESObjectREFR* a_ref)
	{
		if (a_markerType > static_cast<std::uint16_t>(RE::MARKER_TYPE::kYouAreHere)) {
			return ForIconName(IconRules::CoMAPName(a_ref));
		}
		if (IsShopByEditorID(a_ref)) {
			return kShops;
		}
		return ForType(static_cast<RE::MARKER_TYPE>(a_markerType));
	}
}
