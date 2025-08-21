/*
 * Bootup.cpp
 *
 *  Created on: 15-Jul-2025
 *      Author: Software4
 */
#include "Bootup.h"
#include "menu_settings.h"
#include "Inflation.h"
#include "alarm_functions.h"
#include "STATE_LOOP.h"

void boot_up();

void boot_up()
{
	my_Menu.loadFromEEPROM();

	home.sel_GARM=my_Menu.last_selected_sub_option[default_garment];
	my_Menu.battery_per=my_Menu.last_selected_sub_option[battery_Indication];
	Runtime.remain_flag=my_Menu.last_selected_sub_option[default_time_display];
	Runtime.target_time=my_Menu.last_selected_sub_option[default_target_time];
	alarm.stby_ctime=my_Menu.last_selected_sub_option[standby_mode];

	my_Menu.rest_time   = my_Menu.last_selected_sub_option[interval_time];
	my_Menu.sigle_mode  = my_Menu.last_selected_sub_option[single_garm_mode];

}
