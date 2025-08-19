Demo of Qt PlatformInputContext::setFocusObject and qApp->focusObject() divergence
======

This is a small demo project that illustrates the issue where the focus object
diverges between QGuiApplication and PlatformInputContext.

Managed to reproduce this issue with Qt 6.8.1 and 6.9.1.


# Dependencies

The usual Qt build tools + qtwebengine.

A nix flake with a devShell is provided, use `nix develop` to enable it.

# Building

Build the CustomInputContext plugin

    cd custominputcontext
    qmake
    make

Return to the top level dir and build the demo app

    cd ../
    qmake
    make

# Running

    QT_PLUGIN_PATH=$(realpath plugins) ./demo

# The issue

The logs upon running should say:

     $./demo
    CustomInputContext created
    === CustomInputContext::setFocusObject() called with: QQuickWidget(0x21043f0)
    === CustomInputContext::setFocusObject() called with: QtWebEngineCore::RenderWidgetHostViewQtDelegateItem(0x2104080)

    === CustomInputContext::setFocusObject() called with: QQuickWidget(0x21043f0)
    qApp->focusObject() ==  QQuickWidget(0x21043f0)
    Web page loaded, clearing webView focus.
    === CustomInputContext::setFocusObject() called with: QObject(0x0)
    webView focus cleared.
    qApp->focusObject() ==  QQuickWidget(0x21043f0)
    Setting webView focus
    === CustomInputContext::setFocusObject() called with: QQuickWidget(0x21043f0)
    === CustomInputContext::setFocusObject() called with: QtWebEngineCore::RenderWidgetHostViewQtDelegateItem(0x2104080)
    webView focus set.
    qApp->focusObject() ==  QQuickWidget(0x21043f0)


**The main issue is that the object passed to `CustomInputContext::setFocusObject`
does not match the final reported `qApp->focusObject()`!**

Curiously, the initial `webView->clearFocus()` seems to already cause a divergence, since
`CustomInputContext::setFocusObject` is called with a null `QObject`, whereas `qApp->focusObject()`
remains at `QQuickWidget`.

Also curiously, unfocusing and focusing the window causes the situation to
"recover":

    # alt-tab to unfocus the window
    === CustomInputContext::setFocusObject() called with: QObject(0x0)
    # alt-tab to refocus the window
    === CustomInputContext::setFocusObject() called with: QQuickWidget(0x21043f0)
    === CustomInputContext::setFocusObject() called with: QtWebEngineCore::RenderWidgetHostViewQtDelegateItem(0x2104080)
    === CustomInputContext::setFocusObject() called with: QQuickWidget(0x21043f0)

Notice the `setFocusObject` is now set to `QQuickWidget`, which matches the
`qApp->focusObject()`.
