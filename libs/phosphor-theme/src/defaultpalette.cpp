// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later
//
// Canonical Phosphor default palette, dark variant.
//
// Source: https://phosphor-works.org/palette/ (CC-BY-SA 4.0).
// Material 3 + ANSI 16 + brand-gradient extensions on deep navy.
//
// This must compile without runtime dependencies, it's the bootstrap
// the shell falls back to when no palette JSON is on disk.

#include "defaultpalette.h"

#include <PhosphorTheme/IThemeService.h>

#include <QColor>
#include <QLatin1String>

namespace PhosphorTheme::detail {

QVariantMap defaultDarkPalette()
{
    QVariantMap p;

    // The 50 Material 3 roles. The values are [roles.dark] of
    // palette/phosphor.toml in the branding repository.

    // Surfaces, from the back forward: void, abyss, navy, then the lifted steps.
    // on_surface_variant is the muted text color of chrome that must not
    // compete with content.
    p.insert(QLatin1String(TokenNames::Background), QColor(QLatin1String("#050916")));
    p.insert(QLatin1String(TokenNames::OnBackground), QColor(QLatin1String("#E6EDFF")));
    p.insert(QLatin1String(TokenNames::Surface), QColor(QLatin1String("#0B1730")));
    p.insert(QLatin1String(TokenNames::SurfaceDim), QColor(QLatin1String("#050916")));
    p.insert(QLatin1String(TokenNames::SurfaceBright), QColor(QLatin1String("#1E293B")));
    p.insert(QLatin1String(TokenNames::SurfaceContainerLowest), QColor(QLatin1String("#03060F")));
    p.insert(QLatin1String(TokenNames::SurfaceContainerLow), QColor(QLatin1String("#050916")));
    p.insert(QLatin1String(TokenNames::SurfaceContainer), QColor(QLatin1String("#070F22")));
    p.insert(QLatin1String(TokenNames::SurfaceContainerHigh), QColor(QLatin1String("#101A36")));
    p.insert(QLatin1String(TokenNames::SurfaceContainerHighest), QColor(QLatin1String("#18244A")));
    p.insert(QLatin1String(TokenNames::SurfaceVariant), QColor(QLatin1String("#1E293B")));
    p.insert(QLatin1String(TokenNames::OnSurface), QColor(QLatin1String("#E6EDFF")));
    p.insert(QLatin1String(TokenNames::OnSurfaceVariant), QColor(QLatin1String("#94A3B8")));
    p.insert(QLatin1String(TokenNames::SurfaceTint), QColor(QLatin1String("#3B82F6")));
    p.insert(QLatin1String(TokenNames::InverseSurface), QColor(QLatin1String("#E6EDFF")));
    p.insert(QLatin1String(TokenNames::InverseOnSurface), QColor(QLatin1String("#0B1730")));

    // Primary (blue-500).
    p.insert(QLatin1String(TokenNames::Primary), QColor(QLatin1String("#3B82F6")));
    p.insert(QLatin1String(TokenNames::OnPrimary), QColor(QLatin1String("#F0F9FF")));
    p.insert(QLatin1String(TokenNames::PrimaryContainer), QColor(QLatin1String("#1E3A8A")));
    p.insert(QLatin1String(TokenNames::OnPrimaryContainer), QColor(QLatin1String("#DBEAFE")));
    p.insert(QLatin1String(TokenNames::InversePrimary), QColor(QLatin1String("#60A5FA")));

    // Secondary (purple-500).
    p.insert(QLatin1String(TokenNames::Secondary), QColor(QLatin1String("#A855F7")));
    p.insert(QLatin1String(TokenNames::OnSecondary), QColor(QLatin1String("#FAF5FF")));
    p.insert(QLatin1String(TokenNames::SecondaryContainer), QColor(QLatin1String("#581C87")));
    p.insert(QLatin1String(TokenNames::OnSecondaryContainer), QColor(QLatin1String("#F3E8FF")));

    // Tertiary (cyan-400).
    p.insert(QLatin1String(TokenNames::Tertiary), QColor(QLatin1String("#22D3EE")));
    p.insert(QLatin1String(TokenNames::OnTertiary), QColor(QLatin1String("#ECFEFF")));
    p.insert(QLatin1String(TokenNames::TertiaryContainer), QColor(QLatin1String("#164E63")));
    p.insert(QLatin1String(TokenNames::OnTertiaryContainer), QColor(QLatin1String("#CFFAFE")));

    // Fixed accents. Each one is the matugen 4.2 scheme-fidelity value for its
    // brand accent as the seed.
    p.insert(QLatin1String(TokenNames::PrimaryFixed), QColor(QLatin1String("#D8E2FF")));
    p.insert(QLatin1String(TokenNames::PrimaryFixedDim), QColor(QLatin1String("#ADC6FF")));
    p.insert(QLatin1String(TokenNames::OnPrimaryFixed), QColor(QLatin1String("#001A42")));
    p.insert(QLatin1String(TokenNames::OnPrimaryFixedVariant), QColor(QLatin1String("#004395")));
    p.insert(QLatin1String(TokenNames::SecondaryFixed), QColor(QLatin1String("#F0DBFF")));
    p.insert(QLatin1String(TokenNames::SecondaryFixedDim), QColor(QLatin1String("#DDB7FF")));
    p.insert(QLatin1String(TokenNames::OnSecondaryFixed), QColor(QLatin1String("#2C0051")));
    p.insert(QLatin1String(TokenNames::OnSecondaryFixedVariant), QColor(QLatin1String("#6900B3")));
    p.insert(QLatin1String(TokenNames::TertiaryFixed), QColor(QLatin1String("#A2EEFF")));
    p.insert(QLatin1String(TokenNames::TertiaryFixedDim), QColor(QLatin1String("#2FD9F4")));
    p.insert(QLatin1String(TokenNames::OnTertiaryFixed), QColor(QLatin1String("#001F25")));
    p.insert(QLatin1String(TokenNames::OnTertiaryFixedVariant), QColor(QLatin1String("#004E5A")));

    // Error (rose-500).
    p.insert(QLatin1String(TokenNames::Error), QColor(QLatin1String("#F43F5E")));
    p.insert(QLatin1String(TokenNames::OnError), QColor(QLatin1String("#FFF1F2")));
    p.insert(QLatin1String(TokenNames::ErrorContainer), QColor(QLatin1String("#881337")));
    p.insert(QLatin1String(TokenNames::OnErrorContainer), QColor(QLatin1String("#FFE4E6")));

    // Outline: blue against navy for an active focus ring, the dimmer
    // primary_container for an inactive separator. Then shadow and scrim.
    p.insert(QLatin1String(TokenNames::Outline), QColor(QLatin1String("#3B82F6")));
    p.insert(QLatin1String(TokenNames::OutlineVariant), QColor(QLatin1String("#1E3A8A")));
    p.insert(QLatin1String(TokenNames::Shadow), QColor(QLatin1String("#000000")));
    p.insert(QLatin1String(TokenNames::Scrim), QColor(QLatin1String("#000000")));

    // The seed of the scheme, the brand blue.
    p.insert(QLatin1String(TokenNames::SourceColor), QColor(QLatin1String("#3B82F6")));

    // Status, ANSI 16 standard + bright variants.
    p.insert(QLatin1String(TokenNames::Success), QColor(QLatin1String("#10B981")));
    p.insert(QLatin1String(TokenNames::SuccessBright), QColor(QLatin1String("#34D399")));
    p.insert(QLatin1String(TokenNames::Warning), QColor(QLatin1String("#FBBF24")));
    p.insert(QLatin1String(TokenNames::WarningBright), QColor(QLatin1String("#FCD34D")));
    p.insert(QLatin1String(TokenNames::ErrorBright), QColor(QLatin1String("#FB7185")));
    p.insert(QLatin1String(TokenNames::Info), QColor(QLatin1String("#22D3EE")));
    p.insert(QLatin1String(TokenNames::InfoBright), QColor(QLatin1String("#67E8F9")));

    // Brand-gradient stops, cyan → blue → purple → rose, the signature
    // four-color sweep used on connected-corner accents and shader
    // backgrounds.
    p.insert(QLatin1String(TokenNames::BrandStop0), QColor(QLatin1String("#22D3EE")));
    p.insert(QLatin1String(TokenNames::BrandStop1), QColor(QLatin1String("#3B82F6")));
    p.insert(QLatin1String(TokenNames::BrandStop2), QColor(QLatin1String("#A855F7")));
    p.insert(QLatin1String(TokenNames::BrandStop3), QColor(QLatin1String("#F43F5E")));

    return p;
}

} // namespace PhosphorTheme::detail
