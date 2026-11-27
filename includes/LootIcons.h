#pragma once

// PNG icons on TrueHUD Recent Loot cards. The form comes from our own TESContainerChangedEvent queue, matched by name.
// INI: [TrueHUD] bRecentLootIcons.
namespace LootIcons
{
	void SetEnabled(bool a_enabled);
	void SetIconScale(double a_scale);
	void Install();
}
