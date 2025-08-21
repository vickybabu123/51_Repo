/*
 * STATE_LOOP.cpp
 *
 *  Created on: 17-Apr-2025
 *      Author: Software4
 */
#include "LPC55S16.h"
#include "Keypad.h"

#include "segment_header.h"
#include "Driver_ADC.h"

#include "Driver_Timer.h"

#include "STATE_LOOP.h"
#include "Inflation.h"
#include "WF100D_Pressure_Sensor.h"
#include "vibration_sensor.h"
#include  "sound.h"
#include "alarm_functions.h"
#include "power_functions.h"
#include "battery_24600.h"
#include "menu_settings.h"
#include "Service_Settings.h"


void akas_intro();


extern uint16_t device_on_flag;
extern uint16_t confirm_count;


//uint8_t run_stop;
extern uint8_t sol_arr[30];
extern uint8_t vol_lvl[6];
extern uint32_t LED_buff[50];
extern uint32_t LED_buff1[4];


extern uint32_t LED_ULN[50];

extern uint16_t disp_LSB[10];
extern uint16_t disp_MSB[10];

extern void DRV_8411_on();
extern void DRV_8411_off();

extern void solei_config(void);


void state_loop();


void off_design_screen();


//uint8_t vol=3;
uint8_t mute_time=0;


void off_full_screen();





extern void reset_variable();

homemanager home;  // Define the global object

homemanager::homemanager()
    : sel_GARM(0), loop(0), g_count(0)
{
    TCF_pressure[0] = 0;
    TCF_pressure[1] = 45;
    TCF_pressure[2] = 50;
    TCF_pressure[3] = 120;

    TCF_MAX_limit[0] = 0;
    TCF_MAX_limit[1] = 65;
    TCF_MAX_limit[2] = 65;
    TCF_MAX_limit[3] = 120;

    TCF_MIN_limit[0] = 0;
    TCF_MIN_limit[1] = 30;
    TCF_MIN_limit[2] = 30;
    TCF_MIN_limit[3] = 100;
}

void homemanager::home_settings()
{
	initialization();

		while(loop)
			{
			   power_status();
			   if(!device_on_flag)break;

			   myBattery.updateStatus();


			   if(!G_sound_light)
			   {
				   KEY_VOL_OFF(vol_lvl[G_sound_level]);
			   }
			   if(Runtime.com_blk)
			   {
				   COLON_ON();
				   if(!sel_GARM)print_string(1,"---");
				   else
				   {
					   print_number(TCF_pressure[sel_GARM],3,0,0,1);
				   }
				   if(!Runtime.target_time)
				   {
					   print_string(7,"0000");
				   }

			   }
			   else
			   {
				   //COLON_OFF();
				   if(!sel_GARM)
				   {
					   print_string(1,"   ");
				   }
				   if(!Runtime.target_time)
				   {
					   print_string(7,"    ");
				   }
			   }

			   handlekeys();
			   alarm.al_err_stop_state();
			}

}
void homemanager::initialization()
{
	    myBattery.home_flag=true;
        loop=1;
        myBattery.BLINK=0;
        alarm.stby_down=alarm.stby_time[alarm.stby_ctime];
       // sel_GARM=my_Menu.last_selected_sub_option[0];
		filtered=0.0;
		sol_arr[0] = 0;
		sol_arr[1] = 0;
		sol_arr[2] = 0;
		sol_arr[3] = 0;
		sol_arr[4] = 0;
		sol_arr[5] = 0;
		solei_config();
		AL_GREEN_LED_OFF
		ALM_NR_TAR_OFF();
		HH_MIN_OFF();
		SECS_OFF();
		HOUR_OFF();                             // Don't show hours
		MIN_OFF();
		ELAPSED_OFF();
		REMAIN_OFF();
		LEG_OUTLINE_ON();
//		LEG_OUTLINE1_ON();
//		LEG_OUTLINE2_ON();

		PRESSURE_ON();
		HOUR_ON();
		MIN_ON();
		TIME_ON();
		BATTERY_ON();
		//KEY_VOL_ON(vol_lvl[G_sound_level]);

		COLON_ON();
		TARGET_ON();
		L_RGB_RED_OFF();
		R_RGB_RED_OFF();
		print_string(7,"0000");
		TimeParts time(Runtime.target_time*60);

		print_time(time.hours,2,0,0,7);
		print_time(time.minutes,2,0,0,9);
		if(!sel_GARM)print_string(1," - ");
		else print_number(TCF_pressure[sel_GARM],3,0,0,1);



        if(sel_GARM==1)
        {

        	 FOOT_WHITE_OFF();

        	 THIGH_RED_OFF();

        	 THIGH_WHITE_ON();
        	 CALF_WHITE_ON();

        }
        else if(sel_GARM==2)
		{
        	THIGH_WHITE_OFF();
			//FOOT_RED_OFF();
			FOOT_WHITE_OFF();

        	 CALF_WHITE_ON();
		}
        else if(sel_GARM==3)
		{
        	THIGH_WHITE_OFF();
        	CALF_WHITE_OFF();
        	 FOOT_WHITE_ON();
		}
		else
		{
			CALF_WHITE_OFF();
			FOOT_WHITE_OFF();
			THIGH_WHITE_OFF();
		}

}
void homemanager::handlekeys()
{
	switch(KEY.value)
					{
					  case MENU_KEY:
					  {
						  beep(1);
						  alarm.goingto_standby_mode();
						  //calibrate_zero_psi();
						  my_Menu.func();

						  if(device_on_flag)
						  {
							  alarm.standby_mode_tohome();
							  beep(1);
						  }

					  }

					   while(KEY.value);
					  break;
					  case START_STOP_KEY:
					  		  {
					  			 KEY_VOL_OFF(vol_lvl[G_sound_level]);
					  			  if(Runtime.target_time && (sel_GARM))
					  			  {
										 loop=0;
										 beep(1);
					  			  }
					  			  else
					  			  {
					  			      if(!sel_GARM)
									  {
										  print_string(1,"SEL");
										  beep(5);
										  delay_ms(100);
										  print_string(4,"gar");
										  //print_string(1,"get");
										  beep(5);
										  for(g_count=0;g_count<3;g_count++)
										  {

											  if(g_count==0) {THIGH_WHITE_ON();CALF_WHITE_ON();}
											  if(g_count==1)  CALF_WHITE_ON();
											  if(g_count==2)  FOOT_WHITE_ON();
											  delay_ms(300);
											  THIGH_WHITE_OFF();CALF_WHITE_OFF();FOOT_WHITE_OFF();
										  }
										  print_string(4,"   ");
										  print_string(1,"   ");
									  }
					  			      else
										  {
											 print_string(1,"SEt");
											 beep(5);
											 delay_ms(100);
											 print_string(1,"tar");
											 print_string(4,"get");
											 beep(5);
											 delay_ms(300);
											 print_string(4,"   ");
											 print_string(1,"   ");
											 print_number(TCF_pressure[sel_GARM],3,0,0,1);
										  }
					  			  }

			                     while(KEY.value);
					  		  }

					  		  break;
					  case THIGH_KEY:
					  		  		  {
										CALF_WHITE_OFF();
										FOOT_WHITE_OFF();
					  		  			if(sel_GARM != 1)
					  		  			{
					  		  			  THIGH_RED_OFF();
					  		  			  THIGH_WHITE_ON();
					  		  			  CALF_WHITE_ON();
					  		  			  sel_GARM=1;
					  		  			  print_number(TCF_pressure[sel_GARM],3,0,0,1);
					  		  			}
					  		  			else
					  		  				{
					  		  			      THIGH_WHITE_OFF();
					  		  			      print_string(1," - ");
					  		  			      sel_GARM=0;
					  		  				}
					  		  		     beep(1);
					  		  			while(KEY.value);

					  		  		  }
					  		  		  break;
					  case CALF_KEY:
					                 {
					                	 THIGH_WHITE_OFF();
					                	 FOOT_WHITE_OFF();
										if(sel_GARM!=2)
										{
										  CALF_WHITE_ON();
										  sel_GARM=2;
										  print_number(TCF_pressure[sel_GARM],3,0,0,1);
										}
										else
											{
											  CALF_WHITE_OFF();
											  print_string(1," - ");
											  sel_GARM=0;
											}
											beep(1);
											while(KEY.value);
					  		  		  }
					  		  		  break;
					  case FOOT_KEY:
					  	  	  	  	  {
										THIGH_WHITE_OFF();
										CALF_WHITE_OFF();
										if(sel_GARM != 3)
										{
											FOOT_WHITE_ON();
											sel_GARM=3;
											print_number(TCF_pressure[sel_GARM],3,0,0,1);
										}
										else
										{
											FOOT_WHITE_OFF();
											sel_GARM=0;
											print_string(1," - ");
										}

										beep(1);
										while(KEY.value);
									  }
					  		  		  break;
					  case PRESS_UP_KEY:
					  		  		  {
					  		  			  if(sel_GARM)
					  		  			  {
											  if(TCF_pressure[sel_GARM]<TCF_MAX_limit[sel_GARM])
											  {
												TCF_pressure[sel_GARM]++;
												beep(1);
											  }
											  else
												  {
													 beep(5);
													 delay_ms(100);
													 beep(5);
													 delay_ms(100);
												  }
											 print_number(TCF_pressure[sel_GARM],3,0,0,1);
					  		  			  }
					  		  			  else
					  		  			  {
					  		  				 beep(5);
					  		  				 delay_ms(100);
					  		  			     beep(5);
					  		  			     delay_ms(100);
					  		  			  }


					  		  		    while((KEY.value) && (longpress< 300));

					  		  		  }
					  		  		  break;
					  case PRESS_DOWN_KEY:
					  		  		  {
					  		  			if(sel_GARM)
					  		  			{
											if(TCF_pressure[sel_GARM]>TCF_MIN_limit[sel_GARM])
												{
													TCF_pressure[sel_GARM]--;
													beep(1);
												}
												else
													{
													 beep(5);
													 delay_ms(100);
													 beep(5);
													 delay_ms(100);
													}
											 print_number(TCF_pressure[sel_GARM],3,0,0,1);
					  		  			}
					  		  			else
					  		  			{
					  		  			 beep(5);
										 delay_ms(100);
										 beep(5);
										 delay_ms(100);
					  		  			}
					  		  		    while((KEY.value) && (longpress< 300));
					  		  		  }
					  		  		  break;
					  case TIME_UP_KEY:
					  		  		  {
					  		  			TARGET_ON();
					  		  		    MIN_ON();
					  		  		    HOUR_ON();
					  		  		    if(Runtime.target_time<1440)
					  		  		    {
					  		  		      Runtime.target_time = Runtime.target_time+5;
					  		  		      beep(1);
					  		  		    }
					  		  		    else
					  		  		    {
					  		  		      beep(5); delay_ms(100);beep(5);delay_ms(100);
					  		  		    }

					  		  		    TimeParts time(Runtime.target_time*60);

										print_time(time.hours,2,0,0,7);
										print_time(time.minutes,2,0,0,9);

					  		  		    //delay_ms(100);
					  		  		    while((KEY.value) && (longpress< 300));
					  		  		  }
					  		  		  break;
					  case TIME_DOWN_KEY:
					  		  		  {
					  		  			TARGET_ON();
										//ELAPSED_OFF();
										//COLON_ON();
					  		  			MIN_ON();
										HOUR_ON();
										if(Runtime.target_time>=5)
										{
											 Runtime.target_time = Runtime.target_time-5;
											beep(1);
										}
										else
										{
										  beep(5); delay_ms(100);beep(5);delay_ms(100);
										}
										TimeParts time(Runtime.target_time*60);
										print_time(time.hours,2,0,0,7);
										print_time(time.minutes,2,0,0,9);


										while((KEY.value) && (longpress< 300));
					  		  		  }
					  		  		  break;
					  case MUTE_KEY:
					  		  		  {
//					  		  			if(!longpress)
//					  		  			{
//					  		  			   longpress=2000;
//					  		  			}
//
//					  		  			if((longpress<200)  && (KEY.value))
//					  		  			{
//					  		  			    beep(1);
//					  		  			    alarm.goingto_standby_mode();
//
//											service.run();
//
//											if(device_on_flag)
//											  {
//												  alarm.standby_mode_tohome();
//											  }
//					  		  			}
//					  		  			else if((!KEY.value) && longpress>1000)
//					  		  			{
					  		  			    beep(1);
											MUTE_ON();
											mute_count=30;
											while(KEY.value);
//					  		  			}
					  		  		  }
					  		  		  break;
					  case VOL_UP_KEY:
					  		  		  {

					  		  		   if(G_sound_level<4)
					  		  		   {
					  		  			G_sound_level++;
					  		  		   }
					  		  		    G_sound_light=5;
					  		  		    KEY_VOL_ON(vol_lvl[G_sound_level]);
										beep(1);
										while(KEY.value);

					  		  		  }
					  		  		 // KEY_VOL_OFF(vol_lvl[G_sound_level]);
					  		  		  break;
					  case VOL_DOWN_KEY:
									  {
										  KEY_VOL_OFF(vol_lvl[G_sound_level]);
										  if(G_sound_level)
										  {
											  G_sound_level--;
										  }
										  G_sound_light=5;
										  KEY_VOL_ON(vol_lvl[G_sound_level]);
											beep(1);
											while(KEY.value);

									  }
									  //KEY_VOL_OFF(vol_lvl[G_sound_level]);
									  break;
					  case CLEAR_KEY:
					                {
						              TCF_pressure[0]=0;
						              TCF_pressure[1]=30;
						              TCF_pressure[2]=45;
						              TCF_pressure[3]=120;
						              print_number(TCF_pressure[sel_GARM],3,0,0,1);

						              Runtime.target_time=1439;
						              TimeParts time(Runtime.target_time*60);
									  print_time(time.hours,2,0,0,7);
									  print_time(time.minutes,2,0,0,9);

						              beep(1);
						              while(KEY.value);
					                 }
									  break;
					  case MENU_CLEAR_KEY:
									  {
										  if(!longedpress)
										  {
											  longedpress=2200;
										  }
										  if (KEY.value && (longedpress < 200))  // means 2s elapsed
										  {
											  	beep(1);
												alarm.goingto_standby_mode();

												service.run();

											if(device_on_flag)
											{
												alarm.standby_mode_tohome();
											}
										  }

									  }
									  break;


					}
}



void off_design_screen()
{
	int a=0;
              for(a=3;a<6;a++)
	 			{
	 				dispbuffer[a]=0x1;
	 				delay_ms(20);
	 				print_string(4,"   ");
	 			}


	 for(a=0;a<3;a++)
	 	{
	 		print_string(a," ");
	 		dispbuffer[a]=0x1;
	 		delay_ms(20);
	 	}
	 print_string(a," ");

		dispbuffer[2]=0x2;
		delay_ms(20);
		dispbuffer[2]=0x4;
		delay_ms(20);
		print_string(1,"   ");

	for(a=2;a>=0;a--)
		{

			dispbuffer[a]=0x8;
			delay_ms(20);
			print_string(1,"   ");
		}

	for(a=5;a>2;a--)
			{
				dispbuffer[a]=0x8;
				delay_ms(20);
				print_string(4,"   ");
			}


			dispbuffer[3]=0x10;
			delay_ms(20);
			dispbuffer[3]=0x20;
			delay_ms(20);
			print_string(4,"   ");

}


void power_off_screen()
{
	SECS_OFF();
	MIN_OFF();
	COLON_OFF();
	TARGET_OFF();
	ELAPSED_OFF();
	PRESSURE_OFF();
	HOUR_OFF();
	HH_MIN_OFF();
	TIME_OFF();
	beep(1);

	print_string(1,"OFF");
	beep(2);beep(1);beep(1);
	delay_ms(200);

	print_string(4,"OFF");
	beep(2);beep(1);beep(1);
	delay_ms(200);

	print_string(7,"OFF");
	beep(2);beep(1);beep(1);

	for(int count=0;count<9;count++)
	{
		print_string(count+1," ");
		delay_ms(50);
	}


	print_string(1,"          ");
	Power_off_beep_sound();

}






