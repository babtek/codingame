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
    int surfaceN; // the number of points used to draw the surface of Mars.
    int tempX=-1;
    int tempY=-1;
    struct landing_site site;
    
    scanf("%d", &surfaceN);
    
    for (int i = 0; i < surfaceN; i++) {
        int landX; // X coordinate of a surface point. (0 to 6999)
        int landY; // Y coordinate of a surface point. By linking all the points together in a sequential fashion, you form the surface of Mars.
        scanf("%d%d", &landX, &landY);
        
        if( i > 0 ) { // won't work on 1st pass, need two numbers to play
            if( tempY - landY == 0 ) { // it's a flat!            
                site.y = landY;
                site.lside = min(tempX, landX);
                site.rside = max(tempX, landX);
                site.width = abs(site.lside - site.rside);
                site.x = site.lside + site.width/2; // midpoint of flat segment
            }
        } // end if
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

        // Write an action using printf(). DON'T FORGET THE TRAILING \n
        // To debug: fprintf(stderr, "Debug messages...\n");
        int transit_angle=35;
        int transit_speed=35;
        int approach_speed=20;
        int brake_angle=90;
        int vSpeedMax=-48;
        int vLandingSpeed=-40;
        int hSpeedMax=70;
        int height=Y-site.y;
        int range =X-site.x;
        site.in_range=0;
        
        if(vSpeed<(vLandingSpeed-2) && power<4) power=1;
        
        // ---- print telemetry --------------------------------------
        fprintf( stderr, "POS: (%d,%d)  SITE: (%d,%d) between %d and %d\n", X, Y, site.x, site.y, site.lside, site.rside);
        fprintf( stderr, "DELTAS: (%d,%d) ", range, height);
        if( X > site.lside && X < site.rside ) {
            site.in_range=1;
            fprintf(stderr, " -IN RANGE-\n");
        } else {
            site.in_range=0;
            fprintf(stderr, "\n");
        }
        
        if( !site.in_range ) {
            
            // perform braking until at hSpeedMax
            if( abs(hSpeed) > hSpeedMax ) fprintf(stderr, "MODE: AERO BRAKE  %d\n", hSpeed );
            else fprintf(stderr, "MODE: TRANSIT  %d\n", range );
            
        } else if( site.in_range ) { // in range modes are either short final or descent
            
            if( abs(hSpeed) > approach_speed ) fprintf(stderr, "MODE: SHORT FINAL  %d\n", hSpeed );
            else fprintf(stderr, "MODE: DESCENT  %d  FUEL:[%d]  THROTTLE:[%d]\n", height, fuel, power );
        }
                
        if( range < 0 ) tilt = -transit_angle;
        else tilt = transit_angle;
        
        if( site.in_range ) { 
            
            if( vSpeed < vSpeedMax ) power = 4;
            
            
            /* // in range, moving at speed - slow down
            vSpeedMax = -39;
            tilt = hSpeed * 2;
            int angle_of_the_dangle=0;  
            
            // don't let vSpeed increase too much on braking
            if( vSpeed < vSpeedMax+5 )
                angle_of_the_dangle = transit_angle+5;
            else
                angle_of_the_dangle = brake_angle;
            
            // stop from tipping at high hSpeed
            if( tilt < -angle_of_the_dangle ) tilt = -angle_of_the_dangle;
            if( tilt >  angle_of_the_dangle ) tilt =  angle_of_the_dangle;
            if( height < 200 ) tilt = 0; // level if close to ground (failsafe)
            //if( tilt <= 10 && height < 500 ) vSpeedMax = -15; // softer landing
            */
        } else { // not in range
            
            if( abs(hSpeed) > hSpeedMax ) // perform AERO BRAKING
                tilt = hSpeed*2;
            
            // stop from tipping at high hSpeed
            if( tilt < -transit_angle ) tilt = -transit_angle;
            if( tilt >  transit_angle ) tilt =  transit_angle;
            
            if( abs(hSpeed) > transit_speed && abs(hSpeed) < hSpeedMax )
                tilt=0; // TRANSIT mode
            
        } // end if (in_range)
        
        //if( vSpeed < vSpeedMax || abs(tilt) > 10) power=4;
        //else power = 0;
        
        tilt=0;
        
        // rotate power. rotate is the desired rotation angle. power is the desired thrust power.
        printf("%d %d\n", tilt, power);
    }

    return 0;
}