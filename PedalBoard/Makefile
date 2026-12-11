# This file contains the rules to generate virtual pipe organ pedalbaord drawings for laser cutting.
# Type 'make' at the command line to generate and view the dxf files
all:	pedalboard.dxf
	librecad pedalboard.dxf
pedalboard.dxf: pedalboard Makefile
	./pedalboard > pedalboard.dxf
#                                             
pedalboard:	pedalboard.c Makefile
	gcc -Wall -Werror pedalboard.c -o pedalboard -lm
clean:
	rm pedalboard.dxf pedalboard
