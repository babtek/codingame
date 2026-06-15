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
 
int main()
{
    int i=0;
    int surfaceN; // the number of points used to draw the surface of Mars.
    int tempX=-1;
    int tempY=-1;
    int high_point=0;
    int highest_point=0;
    int impulse=0;
    int direction=0;
    struct landing_site site;
    
    scanf("%d", &surfaceN);
    
    int map[surfaceN][2];
    
    for (i=0; i < surfaceN; i++) {
        int landX; // X coordinate of a surface point. (0 to 6999)
        int landY; // Y coordinate of a surface point. By linking all the points together in a sequential fashion, you form the surface of Mars.
        scanf("%d%d", &landX, &landY);
        
        map[i][0] = landX;
        map[i][1] = landY;
        
        if( i > 0 ) { // won't work on 1st pass, need two numbers to play
            if( tempY - landY == 0 ) { // it's a flat!            
                site.y = landY;
                site.lside = min(tempX, landX);
                site.rside = max(tempX, landX);
                site.width = abs(site.lside - site.rside);
                site.x = site.lside + site.width/2; // midpoint of flat segment
            }
        } // end if
        
        if( highest_point < landY ) highest_point = landY;
        tempX = landX;
        tempY = landY;       
    } // end for
    
    // game loop
    while (1) {
        int X;
        int Y;
        int hSpeed; // the horizontal speed (in m/s), can be negative.
        int vSpeed; // the vertical speed (in m/s), can be negative.
        int fuel; // the quantity of remaining fuel in liters.
        int tilt; // the rotation angle in degrees (-90 to 90).
        int power; // the thrust power (0 to 4).
        scanf("%d%d%d%d%d%d%d", &X, &Y, &hSpeed, &vSpeed, &fuel, &tilt, &power);

        // find highest point between X and landing site
        tempY=0;
        for( i=0; i<surfaceN; i++ ) {
            if( X < site.x && map[i][0] < site.x && map[i][0] > X) {
                if( map[i][1] > tempY ) tempY = map[i][1];
            } else if( X > site.x && map[i][0] > site.x && map[i][0] < X ) {
                if( map[i][1] > tempY ) tempY = map[i][1];
            }
        } // end for
        
        high_point = tempY;
        if( hSpeed < 0 ) direction=-1;
        else if( hSpeed > 0 ) direction=1;

        // Write an action using printf(). DON'T FORGET THE TRAILING \n
        // To debug: fprintf(stderr, "Debug messages...\n");
        int transit_angle=35;
        int transit_speed=35;
        int approach_speed=20;
        int brake_angle=90;
        int vSpeedMax=-40; // transit vSpeed
        int hSpeedMax=70;
        int height=Y-site.y;
        int range =X-site.x;
        int speed = abs(hSpeed);
        site.in_range=0;
        
        // ---- print telemetry --------------------------------------
        fprintf( stderr, "POS: (%d,%d)  SITE: (%d,%d) between %d and %d\n", X, Y, site.x, site.y, site.lside, site.rside);
        fprintf( stderr, "DELTAS: (%d,%d) ", range, height);
        if( X > site.lside-(speed*4) && X < site.rside+(speed*4) ) {
            site.in_range=1;
            fprintf(stderr, " -IN RANGE-\n");
        } else {
            site.in_range=0;
            fprintf(stderr, "\n");
        }
        
        if( !site.in_range ) {
            // perform braking until at hSpeedMax
            if( speed > hSpeedMax ) fprintf(stderr, "MODE: AERO BRAKE  %d\n", hSpeed );
            else fprintf(stderr, "MODE: TRANSIT  %d\n", range );
        } else if( site.in_range ) { // in range modes are either short final or descent
            if( speed > approach_speed ) fprintf(stderr, "ABOVE APPROACH SPEED (%d)  hSpeed:%d  \n", approach_speed, hSpeed );
            else fprintf(stderr, "MODE: DESCENT  %d  FUEL:[%d]\n", height, fuel );
        }
                
        if( range < 0 ) tilt = -transit_angle;
        else tilt = transit_angle;
        
        
        if( site.in_range ) { // in range, moving at speed - slow down
            
            vSpeedMax = -38;
            tilt = hSpeed * 2;
            
            // don't let vSpeed increase too much on braking
            // brake to maximum angle possible while preserving descent rate of -40
            
            if( vSpeed > vSpeedMax ) { // not falling too fast
            
                //fprintf(stderr, "not falling too fast - vSpeed:%d vMax:%d", vSpeed, vSpeedMax );
                if( speed < approach_speed ) tilt = hSpeed/2;
                if( speed > approach_speed ) tilt = brake_angle*direction;
                
            } else { // falling too fast
            
                //fprintf(stderr, "falling too fast - vSpeed:%d vMax:%d\n", vSpeed, vSpeedMax );
                if( speed < approach_speed ) { 
                    tilt = hSpeed;
                    //fprintf( stderr, "approach speed ok - hSpeed:%d hMax:%d", hSpeed, hSpeedMax );
                }
                if( speed > approach_speed ) {
                    tilt = 22 * direction;
                    //fprintf( stderr, "approach speed too fast - hSpeed:%d hMax:%d", hSpeed, hSpeedMax);
                }
            } // end if
  
            if( height < 200 ) tilt=0; // level if too close to ground (failsafe)
            
        } else { // not in range

            // vSpeedMax controls the descent rate, needs to be set correctly for each test case
            if( height < 750 ) vSpeedMax = 0;
            else if( Y < high_point + 500 ) vSpeedMax = -18;
            else vSpeedMax = -40;
            
            if( speed > hSpeedMax ) // perform AERO BRAKING
                tilt = hSpeed*2;
            
            
            // stop from tipping at high hSpeed
            if( tilt < -transit_angle ) tilt = -transit_angle;
            if( tilt >  transit_angle ) tilt =  transit_angle;
            
            if( speed > transit_speed && abs(hSpeed) < hSpeedMax )
                tilt=0; // TRANSIT mode
            
            
            if( vSpeed < vSpeedMax && abs(tilt) == transit_angle ) tilt /= 2;
            
            
            // slow down on approach to landing pad
            if( height < 750 && abs(X-site.x) < site.width*1.5 ) {
                if( speed > approach_speed ) tilt = 15 * direction;
            } 
                
            
        } // end if (in_range)
        fprintf(stderr, "vSpeedMax:%d  high_point:%d", vSpeedMax, high_point );
        if( vSpeed < vSpeedMax || abs(tilt) > 10 ) power=4;
        else power = 2;
        
        if( impulse < 4 && highest_point != site.y ) power = 0;
        
        // rotate power. rotate is the desired rotation angle. power is the desired thrust power.
        printf("%d %d\n", tilt, power);
        
        impulse++;
    } // end while

    return 0;
}