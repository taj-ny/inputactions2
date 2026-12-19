# InputActions²
Library for processing, filtering and emitting input events with C++/JavaScript extension support. A fork of [InputActions](https://github.com/InputActions)
but without declarative configuration, though I may write a plugin for that eventually.

Features:
- input processing can be done in C++ or JavaScript
- input events are sent through a chain of custom input event handlers installed at requested positions
- each input event handler can block an event, preventing further handlers and the compositor from processing it
- each input event handler can emit a synthetic event starting from the next handler in the chain

# Dependencies
- [Andromeda](https://github.com/taj-ny/andromeda)
- Qt 6
    - DBus

# Hosts
The library does not source and generate input events on its own, it requires a host that will load the library, implement the necessary functions and provide
input events. The following hosts are available:
- [InputActions² KWin Host](https://github.com/taj-ny/inputactions-kwin-host) - For KDE Plasma