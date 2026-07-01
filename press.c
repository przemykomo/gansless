#include <X11/Xlib.h>
#include <X11/extensions/XTest.h>

int press() {
    Display *display = XOpenDisplay(NULL);
    if (!display) {
        return 1;
    }

    XTestFakeButtonEvent(display, 1, True, CurrentTime);
    XFlush(display);

    XTestFakeButtonEvent(display, 1, False, CurrentTime);
    XFlush(display);

    XCloseDisplay(display);

    return 0;
}
