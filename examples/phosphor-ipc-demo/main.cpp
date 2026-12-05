// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: GPL-3.0-or-later
//
// phosphor-ipc-demo. Acceptance harness for phosphor-libs/libs/phosphor-ipc and
// any program of PhosphorIpcCli, such as the control program of an app
// (`<app>ctl` below).
//
// QGuiApplication + IpcRouter bound to a per-build socket path
// (overridable via --socket / $PHOSPHOR_IPC_DEMO_SOCKET). The QML side
// declares three IpcTargets (greet, count, set-value) that
// `<app>ctl call`, `<app>ctl schema`, and
// `<app>ctl subscribe` exercise. Window shows registered
// targets + most recent socket activity.

#include "DemoController.h"

#include <PhosphorIpc/IpcEngine.h>
#include <PhosphorIpc/IpcRouter.h>

#include <QCommandLineOption>
#include <QCommandLineParser>
#include <QGuiApplication>
#include <QProcessEnvironment>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QString>

int main(int argc, char* argv[])
{
    QGuiApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("Phosphor"));
    QCoreApplication::setApplicationName(QStringLiteral("phosphor-ipc-demo"));

    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("phosphor-ipc acceptance harness"));
    parser.addHelpOption();
    QCommandLineOption socketOption(QStringList{QStringLiteral("socket"), QStringLiteral("s")},
                                    QStringLiteral("Socket path to listen on. Defaults to $PHOSPHOR_IPC_DEMO_SOCKET, "
                                                   "then to a per-build path."),
                                    QStringLiteral("path"));
    parser.addOption(socketOption);
    parser.process(app);

    QQuickStyle::setStyle(QStringLiteral("Basic"));

    // demoController is declared BEFORE the engine so reverse-
    // order destruction tears the engine down first; mirrors the
    // phosphor-popout-demo / phosphor-registry-demo precedent.
    PhosphorIpcDemo::DemoController demoController;

    // Resolve socket path priority: --socket > $PHOSPHOR_IPC_DEMO_SOCKET
    // (the variable that phosphor-ipc gives the app phosphor-ipc-demo) > the
    // PHOSPHOR_IPC_DEMO_SOCKET CMake injection. The name PHOSPHOR_SOCKET
    // belongs to the compositor.
    QString socketPath = parser.value(socketOption);
    if (socketPath.isEmpty()) {
        socketPath = QProcessEnvironment::systemEnvironment().value(QStringLiteral("PHOSPHOR_IPC_DEMO_SOCKET"));
    }
#ifdef PHOSPHOR_IPC_DEMO_SOCKET
    if (socketPath.isEmpty()) {
        socketPath = QStringLiteral(PHOSPHOR_IPC_DEMO_SOCKET);
    }
#endif
    const bool routerOk = demoController.start(socketPath);
    if (!routerOk) {
        // socketPath is the path the user / CMake injection
        // REQUESTED; demoController.socketPath() is empty when start
        // fails (IpcRouter::socketPath documents "Empty if start()
        // has not been called or failed"). Log the requested path so
        // the diagnostic actually carries useful context.
        qWarning("phosphor-ipc-demo: router failed to start on '%s' (see preceding log)",
                 qPrintable(socketPath.isEmpty() ? QStringLiteral("<no path>") : socketPath));
    }
    // Startup banner is left to the QML status panel rather than a
    // qInfo. Qt suppresses qInfo by default and forcing
    // QLoggingCategory::setFilterRules here would clobber the
    // user's QT_LOGGING_RULES.

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("demoController"), &demoController);
    // Install router on the engine so IpcTarget instances declared
    // in QML can locate it during componentComplete.
    PhosphorIpc::IpcEngine::install(&engine, demoController.router());

    engine.loadFromModule(QStringLiteral("Phosphor.IpcDemo"), QStringLiteral("Main"));
    if (engine.rootObjects().isEmpty()) {
        qWarning("phosphor-ipc-demo: failed to load Phosphor.IpcDemo/Main.qml");
        return 1;
    }
    return app.exec();
}
