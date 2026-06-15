#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define min(a, b) (((a) < (b)) ? (a) : (b)) 
#define max(a, b) (((a) > (b)) ? (a) : (b))

/**
 * Auto-generated code below aims at helping you parse
 * the standard input according to the problem statement.
 **/
 
 struct landing_site {
    int x;
    int y;
    int lside;
    int rside;
    int width;
    int in_range;
 };
 
 struct parabolic_arc {
    int x[10];
    int y[10];
    int apex_x;
    int apex_y;
    int end_x;
    int end_y;
    int start_x;
    int start_y;
 };
 
 struct cubic_arc {
    int x[10];
    int y[10];
    int apex_x;
    int apex_y;
    int end_x;
    int end_y;
    int start_x;
    int start_y;
 };
 
 struct line_segment {
    int x[10];
    int y[10];
    int start_x;
    int start_y;
    int end_x;
    int end_y;
    int distance;
};

int get_point( int x, int y, float percentage ) { // used in bezier calcs
    int diff = y - x;
    return x + ( diff * percentage );
} 

/*
To find orientation of ordered triplet (p, q, r).
The function returns following values
    0 –> p, q and r are colinear
    1 –> Clockwise
    2 –> Counterclockwise
*/
int orientation(double px, double py, double qx, double qy, double rx, double ry) {
     
    // See 10th slides from following link for derivation of the formula
    // http://www.dcs.gla.ac.uk/~pat/52233/slides/Geometry1x1.pdf
    double val = (qy - py) * (rx - qx) - (qx - px) * (ry - qy);
        
    if (val == 0) return 0;  // colinear
    return (val > 0) ? 1 : 2; // clock or counterclock wise

 }

int on_segment( double px, double py, double qx, double qy, double rx, double ry) {
    
    // Given three colinear points p, q, r, 
    // check if q lies on line segment ‘pr’
    int colinear = 0;
    
    if( qx <= max(px, qx) && qx >= min(px, rx) &&
        qy <= max(py, ry) && qy >= min(py, ry) ) 
            colinear=1;
         
    return colinear;
}

// The main function that returns true 
// if line segment ‘p1q1’ and ‘p2q2’ intersect.
int do_intersect(int p1x, int p1y, int q1x, int q1y, int p2x, int p2y, int q2x, int q2y ) {
    // Find the four orientations needed 
    // for general and special cases
    int o1 = orientation(p1x, p1y, q1x, q1y, p2x, p2y);
    int o2 = orientation(p1x, p1y, q1x, q1y, q2x, q2y);
    int o3 = orientation(p2x, p2y, q2x, q2y, p1x, p1y);
    int o4 = orientation(p2x, p2y, q2x, q2y, q1x, q1y);
    // General case
    if (o1 != o2 && o3 != o4)
           return 1;
    // Special Cases
    // p1, q1 and p2 are colinear and p2 lies on segment p1q1
    if (o1 == 0 && on_segment(p1x, p1y, p2x, p2y, q1x, q1y )) return 1;
    // p1, q1 and p2 are colinear and q2 lies on segment p1q1
    if (o2 == 0 && on_segment(p1x, p1y, q2x, q2y, q1x, q1y )) return 1;
    // p2, q2 and p1 are colinear and p1 lies on segment p2q2
    if (o3 == 0 && on_segment(p2x, p2y, p1x, p1y, q2x, q2y )) return 1;
    // p2, q2 and q1 are colinear and q1 lies on segment p2q2
    if (o4 == 0 && on_segment(p2x, p2y, q1x, q1y, q2x, q2y)) return 1;
    return 0; // Doesn’t fall in any of the above cases
}

int get_distance( int x1, int y1, int x2, int y2) { // find distance between two points
    long l = (x2-x1)*(x2-x1) + (y2-y1)*(y2-y1);   
    return sqrt( l);
}
 
int main() {
    int surfaceN; // the number of points used to draw the surface of Mars.
    struct landing_site site;
    int approach_speed=10;
    int transit_angle=13;
    int transit_speed=26;
    int brake_angle=90;
    int vSpeedMax=-32; // transit vSpeed
    int point_count=0;
    int hSpeedMax=40;
    site.in_range=0;
    int fuel=0;     // the quantity of remaining fuel in liters.
    int x=0;
    int y=0;
    int tilt=0;     // the rotation angle in degrees (-90 to 90).
    int otto=0;
    int aim_x=0;
    int aim_y=0;
    int hSpeed=0;   // the horizontal speed (in m/s), can be negative.
    int vSpeed=0;   // the vertical speed (in m/s), can be negative.
    int heading=0;
    int throttle=0; // the thrust power (0 to 4).
    int short_final=0;
    int range_to_site=0;
    int autopilot_mode=0;
    int highest_point_x=0;
    int highest_point_y=0;
    int height_above_site=0;
    struct parabolic_arc arc;
    struct line_segment line;
    
    scanf("%d", &surfaceN);
    int map[surfaceN][2];  // map[i][0] is X, map[i][1] is Y
    
    for (int i = 0; i < surfaceN; i++) {

        // X coordinate of a surface point - 0 to 6999
        // Y coordinate of a surface point - 0 to ????
        // By linking all the points together in a 
        // sequential fashion, you form the surface of Mars.
        
        scanf( "%d%d", &map[i][0], &map[i][1] );
        
        if( highest_point_y < map[i][1] ) {
            highest_point_x = map[i][0];
            highest_point_y = map[i][1];
        }
        
        if( i > 0 ) { // won't work on 1st pass, need two numbers to play
            if( map[i-1][1] - map[i][1] == 0 ) { // it's a flat!            
                site.y = map[i][1];
                site.lside = min(map[i-1][0], map[i][0] );
                site.rside = max(map[i-1][0], map[i][0] );
                site.width = abs(site.lside - site.rside);
                site.x = site.lside + site.width/2; // midpoint of flat segment
                arc.start_x = -9000;
                arc.start_y = -9000;
            } // end if
        } // end if
    } // end for

    while (1) {     // game loop

        scanf("%d%d%d%d%d%d%d", &x, &y, &hSpeed, &vSpeed, &fuel, &tilt, &throttle);
        int i=0;
        int collision_count=0;
        height_above_site = y-site.y;
        range_to_site = get_distance( x, y, site.x, site.y );
        arc.start_x = x;
        arc.start_y = y;
        line.start_x;
        line.start_y;
        line.end_x = site.x;
        line.end_y = site.y;
        
        if( x < site.lside ) heading = 0;
        else if( x > site.lside ) heading = 1;
        
        // do collision detection
        // int do_intersect(int p1x, int p1y, int p2x, int p2y, int q1x, int q1y, int q2x, int q2y ) {
        // p1q1 is line segment 1 (lander to site); p2q2 is the currently selected landscape segment
        for (i=0; i<(surfaceN-1); i++ ) {
            
            if( do_intersect( x, y, site.x, site.y, map[i][0], map[i][1], map[i+1][0], map[i+1][1] ) == 1 ) 
                collision_count++;
            
        } // end for
        
        // ---- START TELEMETRY --------------------------------------------------------------------------------
        fprintf( stderr, "POS: (%d,%d)  SITE: (%d,%d)  SITE BLOCKED:[%d]\n", x, y, site.x, site.y, collision_count );
        if( x > site.lside && x < site.rside && y < highest_point_y ) {
            site.in_range=1;
            fprintf(stderr, " -IN RANGE-\n");
            otto=0;  
        } else {
            site.in_range=0;
            fprintf(stderr, "\n");
        }
        if( !site.in_range ) {
            if( abs(hSpeed) > hSpeedMax ) fprintf(stderr, "MODE: AERO  BRAKE  SPEED:[%d]  TILT:[%d]\n", hSpeed, tilt );
            else if( short_final == 1 )   fprintf(stderr, "MODE: SHORT FINAL  SPEED:[%d]  TILT:[%d]\n", hSpeed, tilt );
            else                                 fprintf(stderr, "MODE:   TRANSIT    SPEED:[%d]  SITE:[%d]  RADALT:[%d]\n", abs(hSpeed), range_to_site, 0000 );
        } else if( site.in_range ) {             fprintf(stderr, "MODE:   DESCENT    RADALT:[%d]  FUEL:[%d]\n", height_above_site, fuel ); }
        // ---- END TELEMETRY --------------------------------------------------------------------------------

        if( autopilot_mode == 0 ) { // calculate the arc
            
            if( collision_count == 1 ) { // straight shot to landing pad
                point_count = 10;
                line.x[0]  = x;
                line.y[0]  = y;
                line.x[point_count] = line.end_x;
                line.y[point_count] = line.end_y;
                line.distance = range_to_site;
                int delta_x = (y - line.end_x) / point_count;
                int delta_y = (y - line.end_y) / point_count;
                for (i=1; i<(point_count-1); i++ ) {
                    line.x[i] = line.x[i-1] + delta_x;
                    line.y[i] = line.y[i-1] + delta_y;
                } // end for
                
                autopilot_mode = 1;  // linear landing approach
                
            } else if( collision_count > 1 ) {
                i=0;
                arc.start_x = x;
                arc.start_y = y;
                arc.apex_x = site.rside;
                arc.apex_y = highest_point_y;
                arc.end_x = site.lside;
                arc.end_y = site.y;
                
                // calculate bezier curve (10 points)
                for( float f=0 ; f<1 ; f+=0.1 ) {
                    
                    // The Green Line
                    int xa = get_point( arc.start_x, arc.apex_x, f );
                    int ya = get_point( arc.start_y, arc.apex_y, f );
                    int xb = get_point( arc.apex_x, arc.end_x, f );
                    int yb = get_point( arc.apex_y, arc.end_y, f );
                    
                    // The Black Dot
                    arc.x[i] = get_point( xa , xb , f );
                    arc.y[i] = get_point( ya , yb , f );            
                    i++;
                } // end for
                point_count = i;
                
                autopilot_mode = 2;  // parabolic motion
            } // end if (collision_count)
            
            if( autopilot_mode > 0 ) otto = 1;
            else otto = 0;
        
        } // end if (autopilot_mode)

/*    
        // print list of points to stderr
        for( i=0; i<point_count; i++ ) {
            fprintf( stderr, "%d,%d ", arc.x[i], arc.y[i] );
            if( i == 4 ) fprintf(stderr, "\n");
        }   
*/    
    
        if( otto == 1 ) { // point otto in the right direction
            int distance_to_point=0;
            int p1=0;
            int p2=0;
            
            switch( autopilot_mode ) {
                case 1:
                    for( i=0; i<point_count-1; i++ ) {
                        if( x <= arc.x[i] && x >= arc.x[i+1] ) {
                            aim_x = arc.x[i+1];
                            aim_y = arc.y[i+1];
                        } // end if
                        if( aim_x == 0 ) {
                            if( x < site.lside ) aim_x = site.rside;
                            else if( x > site.lside ) aim_x = site.lside;
                            aim_y = highest_point_y;   
                        }
                    } // end for 
                    break;
                case 2:
                    for( i=0; i<point_count-1; i++ ) {
                        if( x <= arc.x[i] && x >= arc.x[i+1] ) {
                            aim_x = arc.x[i+1];
                            aim_y = arc.y[i+1];
                        } // end if
                    } // end for   
                    if( collision_count > 1 && abs(x-site.x) < 2*site.width ) {
                        if( x < site.lside ) aim_x = site.rside;
                        else if( x > site.lside ) aim_x = site.lside;
                        aim_y = highest_point_y + 200;
                    }
                    break;
                case 4:
                    break;
                default:
                    autopilot_mode=0;
                    break;
            } // end switch
        } // end if (pointing otto)
        
        if( x - site.x < 0 ) tilt = -transit_angle;
        else tilt = transit_angle;
        
        if( site.in_range ) { // in range, moving at speed - slow down
            int angle_of_the_dangle=0;  
            vSpeedMax = -20;
            tilt = hSpeed * 2;
            otto = 0;
            
            // don't let vSpeed increase too much on braking
            if( vSpeed < vSpeedMax ) angle_of_the_dangle = transit_angle;
            else                     angle_of_the_dangle = brake_angle;
            
            // stop from tipping at high hSpeed
            if( tilt < -angle_of_the_dangle ) tilt = -angle_of_the_dangle;
            if( tilt >  angle_of_the_dangle ) tilt =  angle_of_the_dangle;
            if( height_above_site < 200 ) tilt = 0; // level if close to ground (failsafe)
            
        } else { // not in range
            
            if( abs(hSpeed) > hSpeedMax ) { // perform AERO BRAKING
                tilt = hSpeed;
                // stop from tipping at high hSpeed
                if( tilt < -brake_angle ) tilt = -brake_angle;
                if( tilt >  brake_angle ) tilt =  brake_angle;
            } // end if (AERO BRAKE)
            
            if( abs(hSpeed) > transit_speed && abs(hSpeed) < hSpeedMax ) { // TRANSIT mode
                        
                if( autopilot_mode == 1 ) { 
                    
                    otto = 1; // otto ist hier to assist yuo
                    
                    // straight line approach, no collisions between lander and site
                    if( abs(hSpeed) < transit_speed ) {
                        if( x - site.x < 0 ) tilt = -transit_angle;
                        else tilt = transit_angle;
                    } else {
                        tilt=0;
                    }
                    
                    if( y > aim_y && vSpeed > vSpeedMax ) throttle = 2;
                    else throttle = 4;
                 
                } else if( autopilot_mode == 2 ) { // parabolic arc, aim for nearest point
                    otto = 1; // otto ist hier to assist yuo
                    
                    if( y > aim_y && vSpeed > vSpeedMax ) { // descend if above current waypoint
                        throttle=2;
                    } else { 
                        throttle=4;
                    }
                    if( abs(hSpeed) > transit_speed ) 
                        tilt=0;
                    
                } else if( autopilot_mode == 4) {
                    tilt = -25;
                    throttle = 4;
                } else { // aim for landing pad
                    if( abs(hSpeed) < transit_speed ) {
                        if( x - site.x < 0 ) tilt = -transit_angle;
                        else tilt = transit_angle;
                    } else {
                        tilt=0;
                    }
                    throttle = 4;
                } // end if (autopilot_mode)
            } else {
                throttle=4;    
            }// end if (TRANSIT mode)
        } // end if (in_range)
        
        if( otto == 1  ) {
            // ---- START TELEMETRY ------------------------------------------------------------------------------------------------------
            fprintf(stderr, "\nAUTOPILOT MODE:[%d],  THROTTLE:%d  TILT:%d  TARGET:%d,%d\n", autopilot_mode, otto, throttle, tilt, aim_x, aim_y );
            // ---- END TELEMETRY --------------------------------------------------------------------------------------------------------
        } else if( vSpeed < vSpeedMax || tilt > abs(10) ) { 
            throttle=4;
        } else {
            throttle=2;
        } // end if
        
        printf("%d %d\n", tilt, throttle);
    }

    return 0;
}