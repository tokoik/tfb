CPPFLAGS	= -I/usr/X11R6/include -DX11 -Wall
LDLIBS	= -L/usr/X11R6/lib -lglut -lGLU -lGL -lm
OBJECTS	= $(subst .cpp,.o,$(wildcard *.cpp))
TARGET	= tfb

$(TARGET): $(OBJECTS)
	$(LINK.cc) $^ $(LOADLIBES) $(LDLIBS) -o $@

clean:
	-rm -f $(TARGET) *.o *~

depend:
	makedepend -- $(CPPFLAGS) -- $(wildcard *.cpp)

# DO NOT DELETE

Gg.o: Gg.h /usr/X11R6/include/GL/gl.h /usr/X11R6/include/GL/glext.h
Gg.o: /usr/include/stddef.h /usr/include/_types.h /usr/include/sys/_types.h
Gg.o: /usr/include/sys/cdefs.h /usr/include/sys/_symbol_aliasing.h
Gg.o: /usr/include/sys/_posix_availability.h /usr/include/machine/_types.h
Gg.o: /usr/include/i386/_types.h /usr/include/inttypes.h
Gg.o: /usr/include/stdint.h /usr/X11R6/include/GL/glu.h
Gg.o: /usr/X11R6/include/GL/glx.h /usr/X11R6/include/X11/Xlib.h
Gg.o: /usr/include/sys/types.h /usr/include/sys/appleapiopts.h
Gg.o: /usr/include/machine/types.h /usr/include/i386/types.h
Gg.o: /usr/include/machine/endian.h /usr/include/i386/endian.h
Gg.o: /usr/include/sys/_endian.h /usr/include/libkern/_OSByteOrder.h
Gg.o: /usr/include/libkern/i386/_OSByteOrder.h /usr/include/sys/_structs.h
Gg.o: /usr/X11R6/include/X11/X.h /usr/X11R6/include/X11/Xfuncproto.h
Gg.o: /usr/X11R6/include/X11/Xosdefs.h /usr/X11R6/include/X11/Xutil.h
Gg.o: /usr/X11R6/include/X11/keysym.h /usr/X11R6/include/X11/keysymdef.h
Gg.o: /usr/X11R6/include/GL/glxext.h /usr/X11R6/include/GL/glut.h
main.o: Gg.h /usr/X11R6/include/GL/gl.h /usr/X11R6/include/GL/glext.h
main.o: /usr/include/stddef.h /usr/include/_types.h /usr/include/sys/_types.h
main.o: /usr/include/sys/cdefs.h /usr/include/sys/_symbol_aliasing.h
main.o: /usr/include/sys/_posix_availability.h /usr/include/machine/_types.h
main.o: /usr/include/i386/_types.h /usr/include/inttypes.h
main.o: /usr/include/stdint.h /usr/X11R6/include/GL/glu.h
main.o: /usr/X11R6/include/GL/glx.h /usr/X11R6/include/X11/Xlib.h
main.o: /usr/include/sys/types.h /usr/include/sys/appleapiopts.h
main.o: /usr/include/machine/types.h /usr/include/i386/types.h
main.o: /usr/include/machine/endian.h /usr/include/i386/endian.h
main.o: /usr/include/sys/_endian.h /usr/include/libkern/_OSByteOrder.h
main.o: /usr/include/libkern/i386/_OSByteOrder.h /usr/include/sys/_structs.h
main.o: /usr/X11R6/include/X11/X.h /usr/X11R6/include/X11/Xfuncproto.h
main.o: /usr/X11R6/include/X11/Xosdefs.h /usr/X11R6/include/X11/Xutil.h
main.o: /usr/X11R6/include/X11/keysym.h /usr/X11R6/include/X11/keysymdef.h
main.o: /usr/X11R6/include/GL/glxext.h /usr/X11R6/include/GL/glut.h
