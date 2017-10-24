all :
	gcc -o flash -Wall flash.c `pkg-config --cflags dbus-1` `pkg-config --libs dbus-1` -lm
clean :
	rm flash
	
