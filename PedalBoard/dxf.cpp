#include <ctype.h>  // isdigit
#include <math.h>   // M_PI, sin, cos
#include <stdbool.h>// true
#include <stdio.h>  // printf
#include <stdlib.h> // abs
#include <string.h> // strlen
// (c)2023 Richard Jones MIT License
// This program generates dxf files for a router circle jig
// The material used is ~9mm MDF
//
// Linear Dimensions in mm
// Angles in degrees

#define CONSTRUCTION_LINES_OFF // Toggle OFF/ON as required

float CutLength = 0; // Accumulate length of cut as we go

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
const int DEFAULT_LINE_WEIGHT= 18; // 0.18mm
const int BYLAYER=256;

int colour = DEFAULT_COLOUR;
int line_weight = DEFAULT_LINE_WEIGHT;


void setColour( int hue ) {
  colour = hue;
}

char layerName[20] = "Start"; 

void setLayerName ( char * name ) {
  strcpy(layerName, name);
}

void setLineWeight( int weight ) {
  line_weight = weight ;
}

void line( float x1,float y1,float x2,float y2) {
  printf( "0\nLINE\n8\n%s\n10\n%f\n20\n%f\n11\n%f\n21\n%f\n370\n%d\n62\n%d\n",
    layerName,x1,y1,x2,y2,line_weight,colour);
  CutLength += fabsf(x1-x2) + fabsf(y1-y2); // correct result for vertical or horizontal lines
  // fprintf( stderr, "line_colour: x1=%f y1=%f  x2=%f y2=%f colour=%d CutLength=%f\n",x1,y1,x2,y2,colour,CutLength);
}

void rectangle (float x1,float y1,float x2,float y2) {
  line( x1,y1, x1,y2);
  line( x1,y2, x2,y2);
  line( x2,y2, x2,y1);
  line( x2,y1, x1,y1);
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
void fingerJoint( float x1,float y1, float gap,float thickness, int nfingers,int flags ) {
 float x2;
 float y2;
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

void text(float x, float y,float textHeight , char *text) {
  printf( "0\n\
TEXT\n\
  5\n\
6C\n\
100\n\
AcDbEntity0\n\
  8\n\
%s\n\
  6\n\
ByLayer\n\
 62\n\
  256\n\
370\n\
  18\n\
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
1\n",layerName,x,y,textHeight,text );
}
void angled_text(float x, float y,float textHeight , char *text, double angle ) {
  printf( "0\n\
TEXT\n\
  5\n\
6C\n\
100\n\
AcDbEntity0\n\
  8\n\
%s\n\
  6\n\
ByLayer\n\
 62\n\
  256\n\
370\n\
  18\n\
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
%f\n\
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
1\n",layerName,x,y,textHeight,text,angle );
}


void circle ( float x, float y,float r) {
  printf("0\nCIRCLE\n8\n%s\n10\n%f\n20\n%f\n40\n%f\n62\n%d\n370\n%d\n",layerName,x,y,r,colour,line_weight); // 62=color,0-black,1=red,3-green ...
  CutLength += ( M_PI * 2 * r );
  // fprintf(stderr,"circle: radius=%f Cut Length = %fmm\n",r,M_PI * 2 * r );
}

/* http://images.autodesk.com/adsk/files/autocad_2012_pdf_dxf-reference_enu.pdf
Arc group codes
Group code	Description	
100		Subclass marker (AcDbCircle)
39		Thickness (optional; default = 0)
10		Center point (in OCS) DXF: X value; APP: 3D point
20,30		DXF: Y and Z values of center point (in OCS)
40		Radius
100		Subclass marker (AcDbArc)
50		Start angle NB Angles are counterclockwise
51		End angle
210		Extrusion direction (optional; default = 0, 0, 1)
		  DXF: X value; APP: 3D vector
220,230		DXF: Y and Z values of extrusion direction (optional)
*/
void arc(double x, double y, double radius, double startAngle, double endAngle){
  printf("0\nARC\n 8\n%s\n10\n%f\n20\n%f\n40\n%f\n50\n%f\n51\n%f\n62\n%d\n"
   ,layerName ,x,y,radius,startAngle,endAngle,colour); // 62=color,0-black,1=red,3-green
  if(endAngle < startAngle ) startAngle+=360;
  CutLength += ( M_PI * 2 * radius*(endAngle-startAngle)/360 );
  // fprintf(stderr,"arc: startAngle=%f endAngle=%f radius=%f length=%f\n",startAngle,endAngle,radius,M_PI * 2 * radius*(endAngle-startAngle)/360);
}

void square ( float x, float y,float r) {
  line ( x-r,y-r, x+r,y-r );
  line ( x+r,y-r, x+r,y+r );
  line ( x+r,y+r, x-r,y+r );
  line ( x-r,y+r, x-r,y-r );
}

// Cuts a horizontal slot for ribbon cable passthrough
// adapt for vertical slots or diagonal when required
void slot ( float x1,float y1,float x2,float y2 , float width ) {
  float w2 = width/2;
  line ( x1,y1-w2,x2,y2-w2);
  line ( x1,y1+w2,x2,y2+w2);
  //circle ( x1,y1,w2);
  //circle ( x2,y2,w2);
  arc( x1,y1,w2,90,270 );
  arc( x2,y2,w2,270,90 );
}

void triangle(float x,float y,float length){
  line (x-length/2,y,x+length/2,y);
  line (x-length/2,y,x,y+length*13.0/15.0);
  line (x+length/2,y,x,y+length*13.0/15.0);
}

void polygon ( float cx,float cy, float radius, float N ){
  float x0=0,y0=0;
  float x,y;
  for ( int i = 0 ; i < N+2 ; i++ ) {
    x = cx + radius * cos(2.0*M_PI*i/N+2.0*M_PI/4.0);
    y = cy + radius * sin(2.0*M_PI*i/N+2.0*M_PI/4.0);
    if ( i > 1 ) {
      line (x0,y0,x,y);
    }
    x0=x; y0=y;
  }
}

void crossHair ( float cx,float cy, float size ){
  line (cx-size,cy     ,cx+size,cy     );
  line (cx     ,cy-size,cx     ,cy+size);
}


// Draw a spiral of hole positions 1mm spacing 
void jig ( double max_rad ) {
  double x;
  double max_x=0;
  double y;
  double max_y=0;
  double radius = 10.0 ;
  double step = 0.0;
  do { 
      double angle = step * 2 * M_PI /10.0;
      x = ( radius + step ) * sin ( angle );
      y = ( radius + step ) * cos ( angle );
      // setLayerName("Cutting");
      //line ( x,y, last_x, last_y); 
      //circle ( x , y , 2 ); 
      //circle ( x , y , 0.2 ); 
      //last_x = x;
      //last_y = y;
      char c_text[20];
      sprintf(c_text,"%1.1f",radius+step);
      if ( c_text[ strlen(c_text)-1 ] == '0' ) {
          sprintf(c_text,"%1.0f",(radius+step) );
      }
      double text_radius = radius+step+2.4; // distance from centre to centre base of text
      double text_angle = 1.0 * atan ( strlen(c_text) / 0.8 / text_radius ) ;
      double xt = text_radius * sin ( angle - text_angle ) ; // NB Slight error due to xt being offset from centre
      double yt = text_radius * cos ( angle - text_angle ) ; // The error makes text at small radius touch the 4mm hole
      if ( ( strcmp ( c_text, "32.5" ) != 0 ) && ( strcmp ( c_text, "27.5" ) != 0 ) ) { 
        setLayerName("Cutting");
        circle ( x , y , 2 ); 
        // circle ( x , y , 0.2 ); 
        setLayerName("Engraving");
        angled_text(xt, yt,3.0 , c_text,-step*36.0);
      }
      if ( radius + step > 22 ) { 
        step += 0.5;
      } else {
        step += 1.0;
      }
      if ( step > 9.5 ) {
        step = 0.0;
        radius += 10;
      }
      if ( fabs(x) > max_x ) max_x = fabs ( x );
      if ( fabs(y) > max_y ) max_y = fabs ( y );
  } while ( radius+step <= max_rad );
  x=59.85/2.0; y = 0; // Router countersunk attachment holes
  circle (  x , y , 4.0 ); // CSK outline
  circle ( -x , y , 4.0 );
  line (x-2.5,y,x+2.5,y); // cross hairs
  line (x,y-2.5,x,y+2.5);
  line ( -x-2.5,y,-x+2.5,y);
  line (-x,y-2.5,-x,y+2.5);
  setLayerName("Cutting");
  circle (  x , y , 2.5 ); // M5 Router attachment screw holes
  circle ( -x , y , 2.5 );
  circle (0,0,4); // Centre hole for router bit
  if ( radius < 102.5 ) { // size of wood scrap!
    max_x = 210.0/2.0-20.0;
    max_y = 285.0/2.0-20.0;
  }
  max_x+=15; max_y+=15;
  rectangle (-max_x,-max_y,max_x,max_y);
  arc( max_x-20, max_y-20, 20 ,  0, 90 );
  arc(-max_x+20, max_y-20, 20 , 90,180 );
  arc(-max_x+20,-max_y+20, 20 ,180,270 );
  arc( max_x-20,-max_y+20, 20 ,270,360 );
  setLayerName("Engraving");
  text(-max_x+10,-max_y+10,6,"Router Circle Jig  V1.0");
  setLayerName("Notes");
  text( -max_x   ,-max_y-20,6 , "Material 9mm MDF");
  text( -max_x   ,-max_y-30,6 , "Layer Names:" );
  text( -max_x+10,-max_y-40,6 , "Cutting");
  text( -max_x+10,-max_y-50,6 , "Engraving");
  text( -max_x+10,-max_y-60,6 , "Notes");
}

int main (int argc , char * argv[] ) {
  // internal dimensions in mm
  double max_radius = -1.0; // set by argv[1] 117.0+thickness+134.0=254 round up 30*9=270 (was 254)
  if ( argc == 2 ) sscanf(argv[1],"%lf",&max_radius);
  if ( max_radius <= 0.0 ) {
    fprintf(stderr,"USAGE: jig <max radius>\n\
    Generates a dxf drawing to stdout for a router circle cutting jig.\n" );
    // fprintf(stderr,"argc=%d max radius=%f argv[1]='%s'\n",argc,max_radius,argv[1]);
    return -1;
  }
  preamble();
  jig(max_radius);
  postamble();
//  fprintf(stderr,"Cut Length = %.0fmm\n\n",CutLength);
  return 0;
}
