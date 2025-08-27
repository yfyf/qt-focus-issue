Demo of missing cursorRectangleChanged event from qtwebengine
====

If you TAB-shift focus between a button and a populated text field two times,
the second time there is no cursorRectangleChanged event emitted.

Reproduced with Qt 6.9.0

# Dependencies

The usual Qt build tools + qtwebengine.

A nix flake with a devShell is provided, use `nix develop` to enable it.

# Building

    qmake
    make

# Running

    ./demo

# Reproducing the issue

Start the demo app and perform the steps below while observing the logs:

1. Enter some text in the input field
2. Press TAB to focus the Button
3. Press Shift+TAB to focus back to the input field, text gets selected
4. Press TAB again to focus the Button
5. Press Shift+TAB to focus back to the input field

Observe that after Steps 1-4 anchorRectangleChanged and cursorRectangleChanged
events are logged. However, after Step 5 no event is logged.
