#pragma once

#include "PNGII_API.h"

#include <functional>

// Replaces world and local map marker icons with the PNG chosen by mapMarkers rules.
namespace MapMarkerIcons
{
	void SetMapsEnabled(bool a_world, bool a_local);
	// 0xRRGGBB multiply tint for world and local map marker PNGs, 0 = untinted.
	void SetTints(std::uint32_t a_world, std::uint32_t a_local);
	void SetCategoryTints(const std::function<std::uint32_t(const char*)>& a_read);
	std::uint32_t ColorFor(const PNGII::API::MapMarkerQuery& a_query);
	std::size_t ActiveCategoryCount();
	// After IconRules::Load.
	void Install();
}
