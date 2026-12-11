#include <ctype.h>  // isdigit
#include <math.h>   // M_PI, sin, cos
#include <stdbool.h>// true
#include <stdio.h>  // printf
#include <stdlib.h> // abs
#include <string.h> // strlen
// (c)Richard Jones 2026 MIT License
// A C program to generate a laser cutting drawing for a pedal board set
// Edit the dimensions to suit your own arrangement
//
// The number of pedal spaces, 14 per octave (no E# or B#)
// Setting 33 results in 29 playable notes 2 octaves + C,C#,D,D#,E these fit in my extended space 1020mm max
// Missing are F,F# and G of a 32 note pedalboard 

// Dimensions: 
// length in mm
// angles in degrees
// Pedal spaces (14 per octave i.e. B# amd E# have no black pedals) ) 
//   33 for 29 note pedalboard
//   35 for 30 note pedalboard
//   37 for 32 note pedalboard 
const int numberOfPedalSpaces = 37;
const double pedalLength	=  550;
const double pedalWidth	=   18; // If too wide for laser cutter, glue thinner sheets together eg 9mm+9mm
const double pedalHeight = 30;
const double pedalHeightSharp = 50;
const double pedalTravel	=   20;
const double pedalSpacing	= 27.1; // V Limited space at my place, normally 30mm or so 
const double pedalToFloor    =  25; // Height of pedal from floor to bottom of pedal
const double pedalToTop   =  12; // Distance from Top of inactive pedal to top of toe board
const double pedalToSpring   =  15; // Distance from bottom of active pedal to spring rod hole
const double sharpLengthMin	=  100;
const double sharpRadius	= 5000;
const double threadedRodDiameter=10;
const double toeBoardHeight=  100; // Reed switch mount
const double heelBoardHeight =  100; // Organ Bench end
const double heelNotchWidth  =   12.5; // Notches to locate pedals toe to heel
const double heelNotchDepth	=    5;
const double heelNotchInset	=   12;
const double magnetThickness	= 1.6; // Magnet dimensions9.3 x 4.5 x 1.6 mm
const double magnetWidth	=    4.5;
const double springRodDiameter = 2.36;
const double concaveRadius = 8.5*12*25.4; //mm. 8' 6" radius for concave pedalboard

double maxX=0.0; // Monitor total cutting dimentsions as we draw
double maxY=0.0;

void preamble( void ){
  printf("%s", "\
0\n\
SECTION\n\
2\n\
ENTITIES\n" );
}


void postamble( void ){
  printf("%s", "\
0\n\
ENDSEC\n\
0\n\
EOF\n" );
}

const int BYBLOCK = 0;
const int BLACK = 0; 
const int RED   = 1;
const int YELLOW= 2;
const int GREEN = 3;
const int CYAN  = 4;
const int BLUE  = 5;
const int MAGENTA=6;
const int WHITE = 7;
const int DEFAULT_COLOUR = WHITE;
const int BYLAYER=256;

int colour = DEFAULT_COLOUR;
void setColour( int hue ) {
  colour = hue;
}

void line( double x1,double y1,double x2,double y2) {
  printf( "0\nLINE\n10\n%f\n20\n%f\n11\n%f\n21\n%f\n62\n%d\n",
  x1,y1,x2,y2,colour);
  if ( maxX < x1 ) maxX = x1;
  if ( maxY < y1 ) maxY = y1;
  if ( maxX < x2 ) maxX = x2;
  if ( maxY < y2 ) maxY = y2;
}

void rectangle (double x1,double y1,double x2,double y2) {
  line( x1,y1, x1,y2);
  line( x1,y2, x2,y2);
  line( x2,y2, x2,y1);
  line( x2,y1, x1,y1);
}

void rectangleCentred (double x,double y,double width,double height) {
  double x1 = x - width/2;
  double y1 = y - height/2;
  double x2 = x + width/2;
  double y2 = y + height/2;
  line( x1,y1, x1,y2);
  line( x1,y2, x2,y2);
  line( x2,y2, x2,y1);
  line( x2,y1, x1,y1);

  line ( x1,y1, x2,y2 ); // Diagonals for testing
  line ( x1,y2, x2,y1 );
}


// Draw toothy finger joint line
// FLAGS
const int DOUBLE_START = 0x100;	// default single
const int DOUBLE_END   = 0x200;	// default single
const int HORIZONTAL   =     0;	// default horizontal
const int VERTICAL     = 0x400; // default horizontal
const int CENTRE_SKIP  = 0x800; // default all gaps
const int FLAG_MASK    = 0x0FF; // middle finger adj mm 127>0>-128
// Set gap +ve or negtive for line direction
// set thickness +ve or negative to choose which side the fingers point
void fingerJoint( double x1,double y1, double gap,double thickness, int nfingers,int flags ) {
 double x2;
 double y2;
 int count = 0;
 int adjust = flags & FLAG_MASK ;
 if ( adjust > FLAG_MASK/2 )
   adjust -= ( FLAG_MASK + 1 ) ;
 for ( int i = 0 ; i < nfingers ; ++i ) {
   if ( flags & VERTICAL ) {
   // Vertical
    x2 = x1 + thickness;
    y2 = y1 + gap;
    if ( flags & DOUBLE_START || ( ( i == ( nfingers - 2 ) ) && ( flags & DOUBLE_END ) ) || 
      ( ( i == nfingers/2 ) && ( flags & CENTRE_SKIP) ) ) {
      y2 += gap;
      flags &= DOUBLE_START ^ -1 ;
      ++i;
    }
    if ( ( i == nfingers/2 ) && ( flags & FLAG_MASK )  ) {
      y2 += adjust;
    }
    // fprintf(stderr,"i=%d nfingers=%d\n",i,nfingers);
    if ( ++count & 1 ) {
      line ( x1,y1, x1,y2 );
      if ( i+1 < nfingers )
        line ( x1,y2, x2,y2 );
    } else {
      line ( x2,y1, x2,y2 );
      if ( i+1 < nfingers )
        line ( x2,y2, x1,y2 );
    }
    y1=y2;
   } else {
   // Hozirontal
    x2 = x1 + gap;
    y2 = y1 + thickness;
    if ( flags & DOUBLE_START || ( ( i == nfingers - 2 ) && ( flags & DOUBLE_END ) )  || 
      ( ( i+1 == nfingers/2 ) && ( flags & CENTRE_SKIP) ) ) {
      x2 += gap;
      flags &= ( DOUBLE_START ^ -1 ) ;
      i++;
    } 
    if ( ( i == nfingers/2 ) && ( flags & FLAG_MASK )  ) {
      x2 += adjust;
    }
    if ( ++count & 1 ) {
      line ( x1,y1, x2,y1 );
      if ( i+1 != nfingers )
        line ( x2,y1, x2,y2 );
    } else {
      line ( x1,y2, x2,y2 );
      if ( i+1 != nfingers )
        line ( x2,y2, x2,y1 );
    }
    x1=x2;
  }
 }
}

void text(double x, double y,double textHeight , char *text) {
  printf( "0\n\
TEXT\n\
  5\n\
6C\n\
100\n\
AcDbEntity0\n\
  8\n\
0\n\
  6\n\
ByLayer\n\
 62\n\
  256\n\
370\n\
   -1\n\
100\n\
AcDbText\n\
 10\n\
%f\n\
 20\n\
%f\n\
 30\n\
0\n\
 40\n\
%f\n\
  1\n\
%s\n\
 50\n\
0\n\
 41\n\
1\n\
 51\n\
0\n\
  7\n\
iso3098\n\
 71\n\
    0\n\
210\n\
0\n\
220\n\
0\n\
230\n\
1\n",x,y,textHeight,text );
}


void circle ( double x, double y,double r) {
  printf("0\nCIRCLE\n10\n%f\n20\n%f\n40\n%f\n62\n%d\n",x,y,r,colour); // 62=color,0-black,1=red,3-green ...
}

/* http://images.autodesk.com/adsk/files/autocad_2012_pdf_dxf-reference_enu.pdf
Arc group codes
Group code	Description	
100		Subclass marker (AcDbCircle)
39		Thickness (optional; default = 0)
10		Center point (in OCS) DXF: X value; APP: 3D point
20,30		DXF: Y and Z values of center point (in OCS)end
40		Radius
100		Subclass marker (AcDbArc)
50		Start angle
51		End angle
210		Extrusion direction (optional; default = 0, 0, 1)
		  DXF: X value; APP: 3D vector
220,230		DXF: Y and Z values of extrusion direction (optional)
*/
void arc(double x, double y, double radius, double startAngle, double endAngle){
  printf("0\nARC\n10\n%f\n20\n%f\n40\n%f\n50\n%f\n51\n%f\n62\n%d\n"
    ,x,y,radius,startAngle,endAngle,colour); // 62=color,0-black,1=red,3-green
  if(endAngle < startAngle ) startAngle+=360;
}

void drawPedalsHorizontal(double x1, double y1 ){
  rectangle( x1,y1, x1+pedalLength,y1+(pedalHeight*numberOfPedalSpaces) ) ;
  for ( int i = 0 ; i < numberOfPedalSpaces ; i++ ) {
    if ( i != 0 ) {
      line ( x1 , y1+(pedalHeight*i), x1+pedalLength, y1+(pedalHeight*i) );
    }
    char msg [80];
    sprintf(msg,"%2d",i+1);
    setColour(RED);
    text ( x1+pedalLength/2, y1+2 + pedalHeight*i,pedalHeight-6 , msg );
    setColour(DEFAULT_COLOUR);
  }
}

void drawPedalsVertical(double x1, double y1 ){
  rectangle( x1,y1, x1+(pedalHeight*numberOfPedalSpaces), y1+pedalLength ) ;
  for ( int i = 0 ; i < numberOfPedalSpaces ; i++ ) {
    if ( i != 0 ) {
      line ( x1+(pedalHeight*i), y1, x1+(pedalHeight*i), y1+pedalLength );
    }
    rectangle(  x1+(pedalHeight*i)+pedalHeight/2-magnetThickness/2, y1+pedalLength, x1+(pedalHeight*i)+pedalHeight/2+magnetThickness/2,  y1+pedalLength-magnetWidth );
    rectangle(x1+(pedalHeight*i), y1+heelNotchInset, 
    	x1+(pedalHeight*i)+heelNotchDepth, y1+heelNotchInset+heelNotchWidth );
    char msg [80];
    sprintf(msg,"%2d",i+1);
    text (  x1 + pedalHeight*i, y1+pedalLength/2, pedalHeight/2, msg );
  }
}

void drawFlatToeBoard(double x1, double y1 ){
  char *note[]={"C","C#","D","D#","E","","F","F#","G","G#","A","A#","B","" };
  double toeBoardLength = numberOfPedalSpaces*pedalSpacing + pedalSpacing-pedalWidth;
  rectangle( x1,y1, x1+toeBoardLength,y1+toeBoardHeight ) ;
  for ( int i = 0 ; i < numberOfPedalSpaces ; i++ ) {
    if ( ((i%14) !=5 )&& ( (i % 14) !=13 ) ) {
    	rectangle( x1+pedalSpacing-pedalWidth+(i*pedalSpacing),y1+pedalToFloor, 
    		x1+pedalSpacing-pedalWidth+(i*pedalSpacing)+pedalWidth,y1+pedalToFloor+pedalHeight ) ;
    	char msg [80];
    	sprintf(msg,"%2d",i+1);
    	text ( 2+x1+pedalSpacing-pedalWidth+(i*pedalSpacing ) , 2+y1+pedalToFloor,pedalHeight/3 , msg );
    	text ( 2+x1+pedalSpacing-pedalWidth+(i*pedalSpacing ) , 2+y1+pedalToFloor+pedalHeight,pedalHeight/3 ,
    		note[i%14] );
    } else {
    	// Tie bar hole location
    	circle(x1+pedalSpacing-pedalWidth+(i*pedalSpacing ) + pedalWidth/2,
    		 2+y1+pedalToFloor, threadedRodDiameter/2 );
    }
  }
}

void drawConcaveToeBoard(double x1, double y1, int toeBoard ) {
  char *note[]={"C","C#","D","D#","E","","F","F#","G","G#","A","A#","B","" };
  double toeBoardWidth = numberOfPedalSpaces*pedalSpacing + pedalSpacing-pedalWidth;
  double slotHeight = pedalHeight;
  if ( toeBoard ) {
    slotHeight = pedalHeight+pedalTravel;
  }
  for ( int i = 0 ; i < numberOfPedalSpaces ; i++ ) {
    double di = i;
    double dx = (di-numberOfPedalSpaces/2.0)*pedalSpacing + pedalSpacing/2.0;
    double dy = sqrt( concaveRadius * concaveRadius - dx * dx );
    fprintf(stderr,"i=%d dx=%f dy=%f\n", i, dx, dy );
    double x = x1+toeBoardWidth/2.0 + dx;
    double y = y1 + concaveRadius - dy + pedalToFloor+slotHeight/2;
    //double y = y1 + concaveRadius - dy + pedalToFloor+(pedalHeight+pedalTravel)/2.0; 
    if ( ((i%14) !=5 )&& ( (i % 14) !=13 ) ) {
    	//rectangleCentred( x1+pedalSpacing/2+(i*pedalSpacing),y1+pedalToFloor+pedalHeight/2, 
    	//	pedalWidth,pedalHeight ) ;
      circle ( x,y, 2.0 );
      rectangleCentred( x , y, pedalWidth, slotHeight ) ;
      //rectangleCentred( x , y+pedalHeight/2+pedalTravel/2, pedalWidth, pedalTravel ) ;
      if ( toeBoard ) {
      	// Draw spring rod hole
        circle ( x, y-pedalToSpring-(pedalHeight+pedalTravel)/2, springRodDiameter/2 );
      }
    	char msg [80];
    	sprintf(msg,"%2d",i);
    	text ( x - pedalWidth/2, y + pedalHeight/2 , pedalHeight/3, msg );
    	text ( x - pedalWidth/2, y - pedalHeight ,	pedalHeight/3, note[i%14] );
    } else {
    	// Tie bar hole location
    	circle(x, y, threadedRodDiameter/2 );
    }
  }
  arc( x1+toeBoardWidth/2, y1+pedalToFloor + slotHeight + concaveRadius, concaveRadius , 270-11,270+11 );
  rectangle( x1,y1, x1+toeBoardWidth, maxY + pedalToTop ) ;
}



void drawFlatHeelBoard(double x1, double y1 ){
  double heelBoardLength = numberOfPedalSpaces*pedalSpacing + pedalSpacing-pedalWidth;
  rectangle( x1,y1, x1+heelBoardLength,y1+heelBoardHeight ) ;
}
 
 // Invoke by typing make
int main (int argc , char * argv[] ) {
  if ( argc !=1 ) {
    fprintf(stderr,"USAGE: enclosure [width]\n\
    Generates a dxf drawing file for an organ pedalboard\n\
    Edit the dimensions at the top of the pedalboard.c to change the design\n" );
    return -1;
  }
  preamble();
  drawConcaveToeBoard(0,maxY,1);
  drawConcaveToeBoard(0,maxY,0);
  //drawFlatHeelBoard(0,maxY);
  //drawPedalsVertical(0,maxY);
  postamble();
  fprintf(stderr,"Material Size %.0f mm x %.0f mm\n\n",maxX,maxY);
  return 0;
}
