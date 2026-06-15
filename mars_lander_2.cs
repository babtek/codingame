using System;
using System.Linq;
using System.IO;
using System.Text;
using System.Collections;
using System.Collections.Generic;

/**
 * Auto-generated code below aims at helping you parse
 * the standard input according to the problem statement.
 **/
public static class flt {
    
    public static int adjust_throttle(int requested_power) {
        
        if( requested_power > 4 ) return 4;
        else if( requested_power < 1 ) return 1;
        else return requested_power;
        
        
    } // end adjust_throttle(int)
    
    public static int adjust_attitude( int requested_angle) {
        
        if( requested_angle > 36 ) return 36;
        else if( requested_angle < -36 ) return -36;
        else return requested_angle;
        
    } // end adjust_attitude(int)
} // end Controls

class Mars_Lander {
    
    static void Main(string[] args) {
        string[] inputs;
        int surfaceN = int.Parse(Console.ReadLine()); // the number of points used to draw the surface of Mars.
        
        
        //Controls c = new Controls();
        
        // declare array to hold surface points (to determine landing site)
        int[,] surface_array = new int[surfaceN,2];
        int[,] lz = new int[3,2]; // left side, landing point (centre), and right side
        
        for (int i = 0; i < surfaceN; i++) {
            
            inputs = Console.ReadLine().Split(' ');
            int land_x = int.Parse(inputs[0]); // X coordinate of a surface point. (0 to 6999)
            int land_y = int.Parse(inputs[1]); // Y coordinate of a surface point. By linking all the points together in a sequential fashion, you form the surface of Mars.
            surface_array[i,0] = land_x;
            surface_array[i,1] = land_y;
            
            if( i>0 ) {
                if( surface_array[i-1,1] == surface_array[i,1] ) {
                    // found lz
                    lz[0,0] = surface_array[i-1,0];
                    lz[1,0] = (surface_array[i-1,0] + surface_array[i,0]) / 2;
                    lz[2,0] = surface_array[i,0];
                    lz[0,1] = lz[1,1] = lz[2,1] = surface_array[i,1];
                } // end if
            } // end if
        } // end for

        // game loop
        while (true)
        {
            inputs = Console.ReadLine().Split(' ');
            int x = int.Parse(inputs[0]);
            int y = int.Parse(inputs[1]);
            int hSpeed = int.Parse(inputs[2]); // the horizontal speed (in m/s), can be negative.
            int vSpeed = int.Parse(inputs[3]); // the vertical speed (in m/s), can be negative.
            int fuel = int.Parse(inputs[4]); // the quantity of remaining fuel in liters.
            int rotate = int.Parse(inputs[5]); // the rotation angle in degrees (-90 to 90).
            int power = int.Parse(inputs[6]); // the thrust power (0 to 4).
            
            // Write an action using Console.WriteLine()
            // To debug: Console.Error.WriteLine("Debug messages...");
            string command;
            int ideal_altitude, over_lz, can_see_lz, lz_width, ideal_descent_rate, aggressive_descent_rate, benign_descent_rate;
            int lz_distance, lander_altitude, hold_altitude, transit_speed, speed, actual_descent;
            
            transit_speed = 40;
            aggressive_descent_rate = -37;
            ideal_descent_rate = 35;
            speed = Math.Abs( hSpeed);
            actual_descent = Math.Abs( vSpeed);
            lz_width = lz[2,0] - lz[0,0];
            lz_distance = x - lz[1,0];
            lander_altitude = y - lz[1,1];
            
            benign_descent_rate = over_lz = can_see_lz = lz_width = hold_altitude = 0;
            
            // define approach line between lander and midpoint of landing site
            ideal_altitude = x - lz[1,0] + lz[1,1];
            
            // check to see if over lz
            if( x >= lz[0,0] && x <= lz[2,0] ) over_lz = 1;
            else over_lz = 0;
            
            if( lander_altitude < ideal_altitude ) hold_altitude = 1;
            else hold_altitude = 0;
             
            Console.Error.WriteLine( "ALT: [" + lander_altitude.ToString() + "]  IDEAL ALT: [" + ideal_altitude.ToString() + "]  LZ DIST: [" + lz_distance.ToString() + "]" );
            
            switch( over_lz) {
                case 0: // not over lz
                    Console.Error.Write( "NOT OVER LZ, ");
                    
                    if( speed > transit_speed+10 ) { // need to slow down but not lose too much altitude
                    
                        Console.Error.Write( "BRAKING ");
                        rotate = flt.adjust_attitude( rotate + (hSpeed / 3));
                        power = flt.adjust_throttle( power + 1 );
                        
                    } else {
                        Console.Error.Write( "ON APPROACH ");
                        
                        if( speed < transit_speed) {
                            
                            if( x - lz[1,0] < 0 ) { // MOVE RIGHT
                            
                                if( hold_altitude == 1 ) { rotate = -5; ideal_descent_rate = benign_descent_rate; }
                                else { rotate = -30; ideal_descent_rate = aggressive_descent_rate; }
                                
                            } else { // MOVE LEFT
                            
                                if( hold_altitude == 1 ) { rotate = 5; ideal_descent_rate = benign_descent_rate; }
                                else { rotate = 30; ideal_descent_rate = aggressive_descent_rate; }
                            }
                            
                            if( speed < transit_speed-5 || vSpeed < ideal_descent_rate ) power = flt.adjust_throttle( power + 1 );
                            else power = flt.adjust_throttle( power - 1 );
                            
                        } else {
                            rotate = 0;
                            
                            if( hold_altitude == 1 ) ideal_descent_rate = benign_descent_rate;
                            else ideal_descent_rate = aggressive_descent_rate;
                            
                            if( vSpeed < ideal_descent_rate ) power = flt.adjust_throttle( power + 1);
                            else power = flt.adjust_throttle( power - 1 );
                        }
                    } // end if
                    break;                
                case 1: // over lz
                    Console.Error.Write( "OVER LZ, ");
                    
                    if( speed > 20 ) {
                        Console.Error.Write( "BRAKING ");
                        
                        rotate = flt.adjust_attitude( rotate + (hSpeed / 3));
                        power = flt.adjust_throttle( power + 1 );
                    } else {
                        Console.Error.Write( "DESCENDING ");
                        
                        if( lander_altitude > 50 ) rotate = flt.adjust_attitude( hSpeed );
                        else rotate = 0;
                        
                        if( lander_altitude < 500 ) ideal_descent_rate = Math.Abs( aggressive_descent_rate) - 3;
                        
                        if(actual_descent > ideal_descent_rate ) power = flt.adjust_throttle( power + 1 );
                        else power = flt.adjust_throttle( power - 1 );
                        
                    } // end if
                    break;
            } // end switch

            // 2 integers: rotate power. rotate is the desired rotation angle (should be 0 for level 1), power is the desired thrust power (0 to 4).
            command = String.Concat( rotate.ToString(), " ", power.ToString() );
            Console.WriteLine( command );
            
        } // end while
    } // end Main
} // end Player