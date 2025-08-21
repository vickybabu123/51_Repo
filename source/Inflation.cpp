/*
 * Inflation.cpp
 *
 *  Created on: 06-May-2025
 *      Author: Software4
 */

#include "LPC55S16.h"
#include "Keypad.h"

#include "segment_header.h"
#include "Driver_ADC.h"
#include "STATE_LOOP.h"
#include "Driver_Timer.h"


#include "SPI.H"
#include "Inflation.h"
#include "WF100D_Pressure_Sensor.h"
#include "alarm_functions.h"
#include  "sound.h"
#include "power_functions.h"
#include "battery_24600.h"
#include "Service_Settings.h"
#include "menu_settings.h"

//
extern uint8_t sol_arr[30];
extern uint8_t vol_lvl[6];
extern uint32_t LED_buff[50];
extern uint32_t LED_buff1[4];


extern uint32_t LED_ULN[50];

extern uint16_t disp_LSB[10];
extern uint16_t disp_MSB[10];

extern void DRV_8411_on();
extern void DRV_8411_off();





void theraphy_loop();








extern uint8_t vol;

extern uint8_t mute_time;








#define EXHAUST_PRESSURE         (80)      // Turn off at or above this

void elaps_time();
void remain_time();

TherapyRuntimeManager  Runtime;

void TherapyRuntimeManager::initializeTherapy()
{
    loop = 1;
    on_count = 0;
    rest_sec =0;
    el_sec_counter = 0;
    therapy_flag=0;

    motor_is_on = false;
    DRV_8411_off();
    L_RGB_RED_OFF();
    R_RGB_RED_OFF();
    TARGET_OFF();
   // ELAPSED_ON();
    motor_on=0;
    live_pressure=0;
    right_gar_rejected=0;
    left_gar_rejected=0;

    home.chamber_sel=0;//reset
    home.chamber[0]=home.TCF_pressure[home.sel_GARM]; // 60
    home.chamber[1]=(home.TCF_pressure[home.sel_GARM]-5); //55
    home.chamber[2]=(home.TCF_pressure[home.sel_GARM]-10); //50
}
void TherapyRuntimeManager::finalizeTherapy()
{
	loop = 0;
    print_string(1, " st");
    print_string(4, "op ");
    beep(5);
    run_state = false;
    on_count = 0;
    sol_arr[0] = sol_arr[1] = sol_arr[2] = 0;
    sol_arr[3] = sol_arr[4] = sol_arr[5] = 0;
    DRV_8411_off();
    solei_config();

    delay_ms(500);
    print_string(4, "   ");
    print_string(1, "   ");
    //el_sec_counter=5400;
    service.load_used_hours(el_sec_counter/60);
    R_RGB_GREEN_OFF();
    L_RGB_GREEN_OFF();
   // total_minutes=el_sec_counter/60;
}
void TherapyRuntimeManager::manageMotor(uint16_t pressure)
{
    if (motor_on)
    {
        if (/*!motor_is_on && */pressure <= (home.chamber[home.chamber_sel])/*PRESSURE_ON_THRESHOLD*/)
        {
            DRV_8411_on();
//            motor_is_on = true;
        }
        else if (/*motor_is_on && */pressure >= (home.chamber[home.chamber_sel]+10)/*PRESSURE_OFF_THRESHOLD*/)
        {
            DRV_8411_off();
           // beep(1);
            motor_is_on = false;
        }
    }
}
void TherapyRuntimeManager::exhaust_Solenoid(uint16_t pressure)
{
    if (live_pressure > EXHAUST_PRESSURE)
    {
        if (on_count >= 0 && on_count < 12)
        {
            sol_arr[0] = 0; solei_config(); delay_ms(1);
            sol_arr[0] = 1; solei_config(); delay_ms(1);
        }
        else if (on_count >= 30 && on_count < 42)
        {
            sol_arr[5] = 0; solei_config(); delay_ms(1);
            sol_arr[5] = 1; solei_config(); delay_ms(1);
        }
    }
}
void TherapyRuntimeManager::near_target_warning()
{
	if(device_on_flag)
	{
		if(Runtime.remaining_time<600)
		{
			ALM_NR_TAR_ON();
			 if(!warn_beep_count)
			 {
				 beep(2);
				 warn_beep_count=2;
			 }

		}
		else
		{
			ALM_NR_TAR_OFF();
		}
	}
}
void TherapyRuntimeManager::handleKeys()
{
    switch (KEY.value)
    {
        case MENU_KEY:
            beep(1); while (KEY.value); break;

        case START_STOP_KEY:
            finalizeTherapy(); while (KEY.value); break;

        case MUTE_KEY:
            live_pressure = 60;
            MUTE_ON();
            mute_time = 30;
            beep(1); while (KEY.value); break;

        case VOL_UP_KEY:
            if (G_sound_level < 4) G_sound_level++;
            KEY_VOL_ON(vol_lvl[G_sound_level]);
            beep(1); while (KEY.value);  KEY_VOL_OFF(vol_lvl[G_sound_level]); break;

        case VOL_DOWN_KEY:
            KEY_VOL_OFF(vol_lvl[G_sound_level]);
            if (G_sound_level) G_sound_level--;
            KEY_VOL_ON(vol_lvl[G_sound_level]);
            beep(1); while (KEY.value);  KEY_VOL_OFF(vol_lvl[G_sound_level]); break;

        case CLEAR_KEY:
            if (!lpress) lpress = 2000;
            if (lpress <= 50)
            {
            	home.TCF_pressure[0] = 0;
            	home.TCF_pressure[1] = 60;
            	home.TCF_pressure[2] = 65;
            	home.TCF_pressure[3] = 120;
                Runtime.target_time = 0;
                print_number(home.TCF_pressure[home.sel_GARM], 3, 0, 0, 4);
                beep(1); while (KEY.value);
            }
            break;
    }
}
void TherapyRuntimeManager::Tasks()
{

	initializeTherapy();

	while(loop)
	{
		power_status();
		if(!device_on_flag)break;

		// myBattery.updateStatus();


		disp_function();

		if(al_led_dly<4)
		{
			AL_GREEN_LED_OFF
			//L_RGB_GREEN_OFF();
		}
		else
		{
			AL_GREEN_LED_ON
			//L_RGB_GREEN_ON();
		}

		 live_pressure = read_smoothed_pressure();

         if(!blink_control)
         {
        	/* if(live_pressure < home.TCF_pressure[home.sel_GARM])
        	 {*/
        		 print_number(live_pressure,3,0,0,1);
        	/* }
        	 else
				 {
        		     print_number(home.TCF_pressure[home.sel_GARM],3,0,0,1);
				 }*/

			  blink_control=0;
         }

         if (el_sec_counter >= (target_time * 60))
         {
                    finalizeTherapy();
                    break;
         }

		if (therapy_flag)
		    {
			    therapy_flag  = false;  // Clear the flag
		        //theraphy_loop();        // fun call every one seconds
			    uniform_therapy_loop();
			   //sequen_therapy_loop();
		    }

		manageMotor(live_pressure);
		print_number(home.chamber[home.chamber_sel],2,0,0,11);

		//Runtime.exhaust_Solenoid(live_pressure);

		//loop = alarm.checkConditions_uniform(live_pressure,on_count);

		// loop = alarm.checkConditions_sequential(live_pressure,on_count);

		near_target_warning();

		handleKeys();

	}

}
void TherapyRuntimeManager::sequen_therapy_loop()
{
    if (rest_sec) rest_sec--;

    if (!rest_sec)
    {
        run_state = true;

        print_number(on_count, 2, 0, 0, 4);

        switch (on_count)
        {
            case 0:
            	 // LEFT SIDE BAG IN SEQUENTIAL
            	if(!right_gar_rejected)
            	{
					DRV_8411_on();
					motor_on = 1;
					motor_is_on = true;
					SEQ_RIGHT_GARM_LOW_INFLATE();
					home.chamber_sel=0;
            	}
            	else
					{
						SEQ_RIGHT_GARM_DEFLATE();
						DRV_8411_off();
						motor_is_on = false;
						motor_on = 0;
					}

                break;

            case 4:
            		if(!right_gar_rejected)
						{
							DRV_8411_on();
							SEQ_RIGHT_GARM_LOW_MID_INFLATE();
							home.chamber_sel=1;
						}
                break;

            case 8:
					if(!right_gar_rejected)
					{
						DRV_8411_on();
						SEQ_RIGHT_GARM_LOW_MID_UPPER_INFLATE();
						home.chamber_sel=2;
					}
                break;

            case 12:
                motor_on = 0;
                SEQ_RIGHT_GARM_DEFLATE();
                DRV_8411_off();
                motor_is_on = false;

                // RIGHT SIDE BAG IN SEQUENTIAL
                if(!left_gar_rejected)
                {
					DRV_8411_on();
					motor_on = 1;
					SEQ_LEFT_GARM_LOW_INFLATE();
					home.chamber_sel=0;
                }
                break;

            case 16:
            	if(!left_gar_rejected)
            	 {
					DRV_8411_on();
					SEQ_LEFT_GARM_LOW_MID_INFLATE();
					home.chamber_sel=1;
            	 }
                break;

            case 20:
            	if(!left_gar_rejected)
            	 {
					DRV_8411_on();
					SEQ_LEFT_GARM_LOW_MID_UPPER_INFLATE();
					home.chamber_sel=2;
            	 }
                break;

            case 24:
                SEQ_LEFT_GARM_DEFLATE();
                SEQ_RIGHT_GARM_DEFLATE();
                home.chamber_sel=0;
                DRV_8411_off();
                motor_on = 0;
                motor_is_on = false;
                rest_sec = my_Menu.break_time[my_Menu.rest_time];
                break;

            default:
                // No action needed
                break;
        }

        on_count++;

        if (on_count > 24)
        {
            on_count = 0;
            DRV_8411_off();
            motor_on = 0;
            motor_is_on = false;
        }

        solei_config();
    }
}


void  TherapyRuntimeManager::uniform_therapy_loop()
{
	if(rest_sec)rest_sec--;

    if(!rest_sec)
	  {
    	run_state = true;

    	 print_number(on_count,2,0,0,4);

		switch(on_count)
		{
		    case 0: //// LEFT SIDE BAG IN uniform
		    	if(! right_gar_rejected)
		    	{
					DRV_8411_on();
					motor_on = 1;
					UNIFORM_RIGHT_GARM_INFLATE();
		    	}
		    	else
		    	{
		    		UNIFORM_LEFT_GARM_DEFLATE();
					DRV_8411_off();
					motor_on = 0;
		    	}
		        break;

		    case 12: // RIGHT SIDE BAG IN uniform
		    	if(! left_gar_rejected)
				{
		    		UNIFORM_RIGHT_GARM_DEFLATE();

					DRV_8411_on();
					motor_on = 1;

					UNIFORM_LEFT_GARM_INFLATE();
				}
		    	else
		    	{
		    		UNIFORM_RIGHT_GARM_DEFLATE();
		    		DRV_8411_off();
		    		motor_on = 0;
		    	}
		        break;

		    case 24:
		    	UNIFORM_RIGHT_GARM_DEFLATE();
		    	UNIFORM_LEFT_GARM_DEFLATE();

		        DRV_8411_off();
		        motor_on = 0;
		        motor_is_on = false;
		        rest_sec = my_Menu.break_time[my_Menu.rest_time];
		        break;

		    default:
		        // No action needed
		        break;
		}

		 on_count++;
		 if(on_count>24)
		{
			on_count=0;
			DRV_8411_off();
			motor_on=0;
			motor_is_on = false;
		}

		 solei_config();
	  }
}



// Main display function — decides whether to show elapsed or remaining time
void TimeDisplay::disp_function()
{
    long calc_remaining = (long)(target_time * 60) - (long)el_sec_counter;  // Compute remaining

       if (calc_remaining < 0)                     // Prevent negative display
           calc_remaining = 0;

       remaining_time = calc_remaining;           // Store remaining time

    if (Runtime.remain_flag==1)
        {
    	    remain_time();
        }       // Show remaining time every 4th call
		else if(!Runtime.remain_flag)
		{
			elaps_time();
		}       // Otherwise show elapsed time


    if (com_blk)
    {
    	COLON_ON();
    	if (Runtime.remain_flag==2)remain_time();
    }                           // Enable blinking colon
    else
    {
    	COLON_OFF();
    	if (Runtime.remain_flag==2)elaps_time();
    }                           // Disable blinking colon

}

// Show elapsed time on display
void TimeDisplay::elaps_time()
{
	 REMAIN_OFF();                               // Turn off "remain" icon
	 ELAPSED_ON();
	 // Turn on "elapsed" icon
    if (el_sec_counter < 600)
    {                 // If less than 10 minutes
		HOUR_OFF();                             // Don't show hours
		MIN_OFF();
		HH_MIN_ON();                           // Hide hour label
		SECS_ON();
        TimeParts time(el_sec_counter);         // Break time into min/sec
        print_time(time.minutes, 2, 0, 0, 7);    // Print minutes

        print_time(time.seconds, 2, 0, 0, 9);    // Print seconds
                                  // Show second label
    }
    else
    {
		HH_MIN_OFF();
		SECS_OFF();                             // Hide seconds
		HOUR_ON();
		MIN_ON();
			// Hide seconds
        TimeParts time(el_sec_counter);
        print_time(time.hours, 2, 0, 0, 7);      // Print hours
        print_time(time.minutes, 2, 0, 0, 9);    // Print minutes
    }
}

// Show remaining time on display
void TimeDisplay::remain_time() {
    ELAPSED_OFF();                              // Turn off elapsed icon
    REMAIN_ON();                                // Turn on remain icon

//    long calc_remaining = (long)(target_time * 60) - (long)el_sec_counter;  // Compute remaining
//
//    if (calc_remaining < 0)                     // Prevent negative display
//        calc_remaining = 0;
//
//    remaining_time = calc_remaining;           // Store remaining time

    if (remaining_time < 600)
       {                 // If less than 10 minutes
    	HOUR_OFF();                             // Don't show hours
    	MIN_OFF();
    	HH_MIN_ON();                           // Hide hour label
    	SECS_ON();

           TimeParts time(remaining_time);         // Break time into min/sec
           print_time(time.minutes, 2, 0, 0, 7);    // Print minutes
                                    // Hide hour label
                                     // Show minute label
           print_time(time.seconds, 2, 0, 0, 9);    // Print seconds
                                 // Show second label
       }
       else
       {
    	   HH_MIN_OFF();
    	   SECS_OFF();                             // Hide seconds
    	   HOUR_ON();
    	   MIN_ON();
           TimeParts time(remaining_time);

           print_time(time.hours, 2, 0, 0, 7);      // Print hours
                                       // Show hour label
                                        // Hide minute label
           print_time(time.minutes, 2, 0, 0, 9);    // Print minutes
       }
}
