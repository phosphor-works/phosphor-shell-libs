// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: GPL-3.0-or-later

#include "PresetPalettes.h"

#include <PhosphorTheme/IThemeService.h>
#include <PhosphorTheme/PaletteStore.h>

#include <QColor>
#include <QLatin1String>

namespace PhosphorThemeDemo {

using PhosphorTheme::TokenNames;

namespace {

// Helper to keep the palette literals readable. Each preset reads as
// a single curly block instead of five dozen `p.insert(...)` calls.
// Each preset sets the 50 Material 3 roles, the 7 status colors and the
// 4 brand stops. Thus no role of the preset before it stays in the store.
struct ColorEntry
{
    const char* name;
    const char* hex;
};

QVariantMap buildPalette(std::initializer_list<ColorEntry> entries)
{
    QVariantMap p;
    for (const auto& e : entries) {
        p.insert(QLatin1String(e.name), QColor(QLatin1String(e.hex)));
    }
    return p;
}

} // namespace

PresetPalettes::PresetPalettes(QObject* parent)
    : QObject(parent)
{
}

QVariantMap PresetPalettes::dark() const
{
    // The canonical Phosphor dark is the built-in default. Read it from
    // the lib's stateless accessor so we never duplicate the hex values
    // here, and so this getter stays free of QFileSystemWatcher / inotify
    // allocations (which a full PaletteStore would incur on every call).
    return PhosphorTheme::PaletteStore::defaultPalette();
}

QVariantMap PresetPalettes::light() const
{
    return buildPalette({
        {TokenNames::Background, "#FAFAFE"},
        {TokenNames::OnBackground, "#1A1A2E"},
        {TokenNames::Surface, "#F4F4FB"},
        {TokenNames::SurfaceDim, "#D8D8E6"},
        {TokenNames::SurfaceBright, "#FFFFFF"},
        {TokenNames::SurfaceContainerLowest, "#FFFFFF"},
        {TokenNames::SurfaceContainerLow, "#F7F7FC"},
        {TokenNames::SurfaceContainer, "#ECECF5"},
        {TokenNames::SurfaceContainerHigh, "#E0E0EE"},
        {TokenNames::SurfaceContainerHighest, "#D4D4E4"},
        {TokenNames::SurfaceVariant, "#D8D8E6"},
        {TokenNames::OnSurface, "#1A1A2E"},
        {TokenNames::OnSurfaceVariant, "#5C5C7A"},
        {TokenNames::SurfaceTint, "#2563EB"},
        {TokenNames::InverseSurface, "#1A1A2E"},
        {TokenNames::InverseOnSurface, "#F4F4FB"},
        {TokenNames::Primary, "#2563EB"},
        {TokenNames::OnPrimary, "#FFFFFF"},
        {TokenNames::PrimaryContainer, "#DBEAFE"},
        {TokenNames::OnPrimaryContainer, "#1E3A8A"},
        {TokenNames::InversePrimary, "#93C5FD"},
        {TokenNames::Secondary, "#9333EA"},
        {TokenNames::OnSecondary, "#FFFFFF"},
        {TokenNames::SecondaryContainer, "#F3E8FF"},
        {TokenNames::OnSecondaryContainer, "#581C87"},
        {TokenNames::Tertiary, "#0891B2"},
        {TokenNames::OnTertiary, "#FFFFFF"},
        {TokenNames::TertiaryContainer, "#CFFAFE"},
        {TokenNames::OnTertiaryContainer, "#164E63"},
        // The fixed roles are the matugen 4.2 scheme-fidelity values for
        // each accent above as the seed.
        {TokenNames::PrimaryFixed, "#DBE1FF"},
        {TokenNames::PrimaryFixedDim, "#B4C5FF"},
        {TokenNames::OnPrimaryFixed, "#00174B"},
        {TokenNames::OnPrimaryFixedVariant, "#003EA8"},
        {TokenNames::SecondaryFixed, "#F0DBFF"},
        {TokenNames::SecondaryFixedDim, "#DDB8FF"},
        {TokenNames::OnSecondaryFixed, "#2C0051"},
        {TokenNames::OnSecondaryFixedVariant, "#6800B4"},
        {TokenNames::TertiaryFixed, "#B7EAFF"},
        {TokenNames::TertiaryFixedDim, "#6CD3F7"},
        {TokenNames::OnTertiaryFixed, "#001F28"},
        {TokenNames::OnTertiaryFixedVariant, "#004E61"},
        {TokenNames::Error, "#DC2626"},
        {TokenNames::OnError, "#FFFFFF"},
        {TokenNames::ErrorContainer, "#FEE2E2"},
        {TokenNames::OnErrorContainer, "#7F1D1D"},
        {TokenNames::Outline, "#2563EB"},
        {TokenNames::OutlineVariant, "#C7D2FE"},
        {TokenNames::Shadow, "#000000"},
        {TokenNames::Scrim, "#000000"},
        {TokenNames::SourceColor, "#2563EB"},
        {TokenNames::Success, "#059669"},
        {TokenNames::SuccessBright, "#10B981"},
        {TokenNames::Warning, "#D97706"},
        {TokenNames::WarningBright, "#F59E0B"},
        {TokenNames::ErrorBright, "#EF4444"},
        {TokenNames::Info, "#0891B2"},
        {TokenNames::InfoBright, "#06B6D4"},
        {TokenNames::BrandStop0, "#06B6D4"},
        {TokenNames::BrandStop1, "#2563EB"},
        {TokenNames::BrandStop2, "#9333EA"},
        {TokenNames::BrandStop3, "#DC2626"},
    });
}

QVariantMap PresetPalettes::sunset() const
{
    return buildPalette({
        {TokenNames::Background, "#1A0F1A"},
        {TokenNames::OnBackground, "#FFE8DC"},
        {TokenNames::Surface, "#2D1B26"},
        {TokenNames::SurfaceDim, "#1A0F1A"},
        {TokenNames::SurfaceBright, "#4A3340"},
        {TokenNames::SurfaceContainerLowest, "#120A12"},
        {TokenNames::SurfaceContainerLow, "#1A0F1A"},
        {TokenNames::SurfaceContainer, "#1F1018"},
        {TokenNames::SurfaceContainerHigh, "#3A2733"},
        {TokenNames::SurfaceContainerHighest, "#443039"},
        {TokenNames::SurfaceVariant, "#4A3340"},
        {TokenNames::OnSurface, "#FFE8DC"},
        {TokenNames::OnSurfaceVariant, "#C9A99A"},
        {TokenNames::SurfaceTint, "#FB923C"},
        {TokenNames::InverseSurface, "#FFE8DC"},
        {TokenNames::InverseOnSurface, "#2D1B26"},
        {TokenNames::Primary, "#FB923C"},
        {TokenNames::OnPrimary, "#1A0F0A"},
        {TokenNames::PrimaryContainer, "#9A3412"},
        {TokenNames::OnPrimaryContainer, "#FED7AA"},
        {TokenNames::InversePrimary, "#C2410C"},
        {TokenNames::Secondary, "#F472B6"},
        {TokenNames::OnSecondary, "#1A0810"},
        {TokenNames::SecondaryContainer, "#831843"},
        {TokenNames::OnSecondaryContainer, "#FCE7F3"},
        {TokenNames::Tertiary, "#FBBF24"},
        {TokenNames::OnTertiary, "#1A0F0A"},
        {TokenNames::TertiaryContainer, "#78350F"},
        {TokenNames::OnTertiaryContainer, "#FEF3C7"},
        // The fixed roles are the matugen 4.2 scheme-fidelity values for
        // each accent above as the seed.
        {TokenNames::PrimaryFixed, "#FFDCC5"},
        {TokenNames::PrimaryFixedDim, "#FFB783"},
        {TokenNames::OnPrimaryFixed, "#301400"},
        {TokenNames::OnPrimaryFixedVariant, "#713700"},
        {TokenNames::SecondaryFixed, "#FFD8E7"},
        {TokenNames::SecondaryFixedDim, "#FFAFD3"},
        {TokenNames::OnSecondaryFixed, "#3D0026"},
        {TokenNames::OnSecondaryFixedVariant, "#85145A"},
        {TokenNames::TertiaryFixed, "#FFDF9F"},
        {TokenNames::TertiaryFixedDim, "#F9BD22"},
        {TokenNames::OnTertiaryFixed, "#261A00"},
        {TokenNames::OnTertiaryFixedVariant, "#5C4300"},
        {TokenNames::Error, "#EF4444"},
        {TokenNames::OnError, "#1A0808"},
        {TokenNames::ErrorContainer, "#7F1D1D"},
        {TokenNames::OnErrorContainer, "#FEE2E2"},
        {TokenNames::Outline, "#FB923C"},
        {TokenNames::OutlineVariant, "#9A3412"},
        {TokenNames::Shadow, "#000000"},
        {TokenNames::Scrim, "#000000"},
        {TokenNames::SourceColor, "#FB923C"},
        {TokenNames::Success, "#84CC16"},
        {TokenNames::SuccessBright, "#A3E635"},
        {TokenNames::Warning, "#FBBF24"},
        {TokenNames::WarningBright, "#FCD34D"},
        {TokenNames::ErrorBright, "#F87171"},
        {TokenNames::Info, "#FB923C"},
        {TokenNames::InfoBright, "#FDBA74"},
        {TokenNames::BrandStop0, "#FBBF24"},
        {TokenNames::BrandStop1, "#FB923C"},
        {TokenNames::BrandStop2, "#F472B6"},
        {TokenNames::BrandStop3, "#EF4444"},
    });
}

QVariantMap PresetPalettes::forest() const
{
    return buildPalette({
        {TokenNames::Background, "#0A1F0F"},
        {TokenNames::OnBackground, "#DDFFEB"},
        {TokenNames::Surface, "#142718"},
        {TokenNames::SurfaceDim, "#0A1F0F"},
        {TokenNames::SurfaceBright, "#1F4030"},
        {TokenNames::SurfaceContainerLowest, "#06150A"},
        {TokenNames::SurfaceContainerLow, "#0A1F0F"},
        {TokenNames::SurfaceContainer, "#0E1F12"},
        {TokenNames::SurfaceContainerHigh, "#1A3322"},
        {TokenNames::SurfaceContainerHighest, "#1E3B28"},
        {TokenNames::SurfaceVariant, "#1F4030"},
        {TokenNames::OnSurface, "#DDFFEB"},
        {TokenNames::OnSurfaceVariant, "#94B89F"},
        {TokenNames::SurfaceTint, "#22C55E"},
        {TokenNames::InverseSurface, "#DDFFEB"},
        {TokenNames::InverseOnSurface, "#142718"},
        {TokenNames::Primary, "#22C55E"},
        {TokenNames::OnPrimary, "#051006"},
        {TokenNames::PrimaryContainer, "#14532D"},
        {TokenNames::OnPrimaryContainer, "#BBF7D0"},
        {TokenNames::InversePrimary, "#15803D"},
        {TokenNames::Secondary, "#84CC16"},
        {TokenNames::OnSecondary, "#050B02"},
        {TokenNames::SecondaryContainer, "#365314"},
        {TokenNames::OnSecondaryContainer, "#ECFCCB"},
        {TokenNames::Tertiary, "#06B6D4"},
        {TokenNames::OnTertiary, "#051A1F"},
        {TokenNames::TertiaryContainer, "#164E63"},
        {TokenNames::OnTertiaryContainer, "#CFFAFE"},
        // The fixed roles are the matugen 4.2 scheme-fidelity values for
        // each accent above as the seed.
        {TokenNames::PrimaryFixed, "#6BFF8F"},
        {TokenNames::PrimaryFixedDim, "#4AE176"},
        {TokenNames::OnPrimaryFixed, "#002109"},
        {TokenNames::OnPrimaryFixedVariant, "#005321"},
        {TokenNames::SecondaryFixed, "#ACF847"},
        {TokenNames::SecondaryFixedDim, "#91DB2A"},
        {TokenNames::OnSecondaryFixed, "#102000"},
        {TokenNames::OnSecondaryFixedVariant, "#304F00"},
        {TokenNames::TertiaryFixed, "#ACEDFF"},
        {TokenNames::TertiaryFixedDim, "#4CD7F6"},
        {TokenNames::OnTertiaryFixed, "#001F26"},
        {TokenNames::OnTertiaryFixedVariant, "#004E5C"},
        {TokenNames::Error, "#EF4444"},
        {TokenNames::OnError, "#FFFFFF"},
        {TokenNames::ErrorContainer, "#7F1D1D"},
        {TokenNames::OnErrorContainer, "#FEE2E2"},
        {TokenNames::Outline, "#22C55E"},
        {TokenNames::OutlineVariant, "#14532D"},
        {TokenNames::Shadow, "#000000"},
        {TokenNames::Scrim, "#000000"},
        {TokenNames::SourceColor, "#22C55E"},
        {TokenNames::Success, "#22C55E"},
        {TokenNames::SuccessBright, "#4ADE80"},
        {TokenNames::Warning, "#EAB308"},
        {TokenNames::WarningBright, "#FACC15"},
        {TokenNames::ErrorBright, "#F87171"},
        {TokenNames::Info, "#06B6D4"},
        {TokenNames::InfoBright, "#22D3EE"},
        {TokenNames::BrandStop0, "#06B6D4"},
        {TokenNames::BrandStop1, "#22C55E"},
        {TokenNames::BrandStop2, "#84CC16"},
        {TokenNames::BrandStop3, "#EAB308"},
    });
}

QStringList PresetPalettes::names() const
{
    return {QStringLiteral("dark"), QStringLiteral("light"), QStringLiteral("sunset"), QStringLiteral("forest")};
}

QVariantMap PresetPalettes::byName(const QString& name) const
{
    if (name == QLatin1String("dark"))
        return dark();
    if (name == QLatin1String("light"))
        return light();
    if (name == QLatin1String("sunset"))
        return sunset();
    if (name == QLatin1String("forest"))
        return forest();
    return {};
}

} // namespace PhosphorThemeDemo
