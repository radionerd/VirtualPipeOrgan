#ifndef _DXF_ #define _DXF_
// (c)2023 Richard Jones MIT License
// This program generates dxf drawing commands to stdout
//
// Angles in degrees


class DXF {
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
char layerName[20] = "Start"; 

int colour = DEFAULT_COLOUR;
int line_weight = DEFAULT_LINE_WEIGHT;
void preamble( void );
void postamble( void );
void setColour( int hue );
void setLayerName ( char * name );
void setLineWeight( int weight );
void line( float x1,float y1,float x2,float y2);
void rectangle (float x1,float y1,float x2,float y2);
void polyPrint( float list[] ); 
void polyPopulateRegular( float destList[] );
void polyMove  ( float srcList[], float destList[], float dx, float dy );
void polyRotate( float srcList[], float destList[], float refx, float refy, float angleDegrees );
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
void fingerJoint( float x1,float y1, float gap,float thickness, int nfingers,int flags );

void text(float x, float y,float textHeight , char *text); 
void angled_text(float x, float y,float textHeight , char *text, double angle );
void circle ( float x, float y,float r);
void arc(double x, double y, double radius, double startAngle, double endAngle);
void square ( float x, float y,float r);
void polygon ( float cx,float cy, float radius, float N );
void crossHair ( float cx,float cy, float size );

}
