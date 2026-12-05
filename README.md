# InputActions²
Library for processing, filtering and emitting input events with C++/JavaScript extension support. A fork of [InputActions](https://github.com/InputActions)
but without declarative configuration, though I may write a plugin for that eventually.

This project does not provide a standard library for JavaScript extensions.

# Dependencies
- [Andromeda](https://codeberg.org/taj_ny/andromeda)
- Qt 6
    - DBus

# Hosts
The library does not source and generate input events on its own, it requires a host that will load the library, implement the necessary functions and provide
input events. The following hosts are available:
- [InputActions² KWin Host](https://codeberg.org/taj_ny/inputactions-kwin-host) - For KDE Plasma
