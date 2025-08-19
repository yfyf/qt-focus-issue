Demo of Qt PlatformInputContext::setFocusObject and qApp->focusObject() divergence
======

This is a small demo project that illustrates the issue where the focus object
diverges between QGuiApplication and PlatformInputContext.

Managed to reproduce this issue with Qt 6.8.1 and 6.9.1.


# Dependencies

The usual Qt build tools.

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
    === CustomInputContext::setFocusObject() called with: QQuickWidget(0x7fffe00069d0)
    === CustomInputContext::setFocusObject() called with: QQuickTextInput(0x63da90)
    === CustomInputContext::setFocusObject() called with: QQuickWidget(0x7fffe00069d0)
    qApp->focusObject() ==  QQuickWidget(0x7fffe00069d0)
    === CustomInputContext::setFocusObject() called with: QWidget(0x7ffffffe3c90)
    view focus cleared.
    qApp->focusObject() ==  QWidget(0x7ffffffe3c90)
    Setting view focus
    === CustomInputContext::setFocusObject() called with: QQuickWidget(0x7fffe00069d0)
    === CustomInputContext::setFocusObject() called with: QQuickTextInput(0x63da90)
    view focus set.
    qApp->focusObject() ==  QQuickWidget(0x7fffe00069d0)

**The main issue is that the object passed to `CustomInputContext::setFocusObject`
does not match the final reported `qApp->focusObject()`!**

Also curiously, unfocusing and focusing the window causes the situation to
"recover":

    # alt-tab to unfocus the window
    === CustomInputContext::setFocusObject() called with: QObject(0x0)
    # alt-tab to refocus the window
    === CustomInputContext::setFocusObject() called with: QQuickWidget(0x7fffe00069d0)
    === CustomInputContext::setFocusObject() called with: QQuickTextInput(0x63da90)
    === CustomInputContext::setFocusObject() called with: QQuickWidget(0x7fffe00069d0)

Notice the `setFocusObject` is now set to `QQuickWidget`, which matches the
`qApp->focusObject()`.
