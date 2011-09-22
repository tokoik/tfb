CPPFLAGS = -I/usr/X11R6/include -DX11 -Wall
LDLIBS = -L/usr/X11R6/lib -lglut -lGLU -lGL -lGLEW -lm
TARGETS = tfb
OBJECTS = main.o gg.o shader.o Matrix.o Trackball.o

$(TARGETS): $(OBJECTS)
	$(CXX) $(CFLAGS) -o $@ $(OBJECTS) $(LDLIBS)

main.o: gg.h shader.h Matrix.h Trackball.h
gg.o: gg.h
shader.o: gg.h shader.h
Matrix.o: gg.h Matrix.h
Trackball.o: Trackball.h

clean:
	-rm -f $(TARGETS) *.o *~
