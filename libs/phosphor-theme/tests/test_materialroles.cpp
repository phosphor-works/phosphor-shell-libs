// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

// The Material 3 role set. TokenNames, the built-in palette and matugen
// must name the same 50 roles, or a template that is written for matugen
// cannot render from the built-in palette.
//
// fixtures/matugen-4.2.json is the output of matugen 4.2.0, not edited:
//   matugen --dry-run --json hex -t scheme-fidelity color hex '#3B82F6'
// The tests read the file, so they do not need the matugen binary.

#include <PhosphorTheme/IThemeService.h>
#include <PhosphorTheme/MatugenRunner.h>
#include <PhosphorTheme/PaletteStore.h>

#include <QColor>
#include <QDir>
#include <QFile>
#include <QSet>
#include <QString>
#include <QTest>
#include <QVariantMap>

using namespace PhosphorTheme;

namespace {

QVariantMap matugenPalette(const QString& mode)
{
    QFile file(QDir(QStringLiteral(PHOSPHORTHEME_FIXTURES)).filePath(QStringLiteral("matugen-4.2.json")));
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    return MatugenRunner().parseMatugenJson(file.readAll(), mode);
}

QSet<QString> materialRoles()
{
    QSet<QString> roles;
    for (const char* role : TokenNames::MaterialRoles) {
        roles.insert(QString::fromLatin1(role));
    }
    return roles;
}

} // namespace

class TestMaterialRoles : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void fixture_parsesInBothModes()
    {
        QCOMPARE(matugenPalette(QStringLiteral("dark")).size(), 50);
        QCOMPARE(matugenPalette(QStringLiteral("light")).size(), 50);
    }

    void materialRoles_areTheRolesOfMatugen()
    {
        const QSet<QString> roles = materialRoles();
        // A name that is in the list two times makes the set smaller.
        QCOMPARE(roles.size(), qsizetype(TokenNames::MaterialRoles.size()));
        const QStringList fixtureKeys = matugenPalette(QStringLiteral("dark")).keys();
        const QSet<QString> fixture(fixtureKeys.cbegin(), fixtureKeys.cend());
        QCOMPARE(QSet<QString>(roles).subtract(fixture), QSet<QString>());
        QCOMPARE(QSet<QString>(fixture).subtract(roles), QSet<QString>());
    }

    void defaultPalette_holdsEveryRole()
    {
        const QVariantMap defaults = PaletteStore::defaultPalette();
        const QStringList roles = matugenPalette(QStringLiteral("dark")).keys();
        QVERIFY(!roles.isEmpty());
        for (const QString& role : roles) {
            QVERIFY2(defaults.value(role).value<QColor>().isValid(), qPrintable(role));
        }
        // The 50 roles, the 7 status colors and the 4 brand stops.
        QCOMPARE(defaults.size(), 61);
        QVERIFY(defaults.size() <= MaxPaletteTokens);
    }

    void matugenPalette_replacesEveryRoleOfTheDefault()
    {
        // A palette from matugen leaves no Material 3 role of the palette
        // before it. The status colors and the brand stops stay, because
        // matugen does not give them.
        const QVariantMap generated = matugenPalette(QStringLiteral("light"));
        const QVariantMap defaults = PaletteStore::defaultPalette();
        PaletteStore store;
        store.applyTokens(generated);
        for (const char* name : TokenNames::MaterialRoles) {
            const QString role = QString::fromLatin1(name);
            QCOMPARE(store.token(role), generated.value(role).value<QColor>());
        }
        QCOMPARE(store.token(QString::fromLatin1(TokenNames::Success)),
                 defaults.value(QString::fromLatin1(TokenNames::Success)).value<QColor>());
        QCOMPARE(store.token(QString::fromLatin1(TokenNames::BrandStop0)),
                 defaults.value(QString::fromLatin1(TokenNames::BrandStop0)).value<QColor>());
        QCOMPARE(store.palette().size(), 61);
    }
};

QTEST_GUILESS_MAIN(TestMaterialRoles)
#include "test_materialroles.moc"
