/**
 * @file menu.h
 * @brief Menu and user interface function declarations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef MENU_H
#define MENU_H

#include "structs.h"

/* ==================== Role Selection ==================== */

/**
 * Display role selection menu and get user's role
 * @return Selected user role
 */
UserRole select_user_role(void);

/**
 * Display welcome screen and system info
 */
void display_welcome(void);

/* ==================== Main Menus ==================== */

/**
 * Run main menu loop based on user role
 * @param role User's role
 */
void run_main_menu(UserRole role);

/**
 * Display and handle receptionist menu
 */
void receptionist_menu(void);

/**
 * Display and handle doctor menu
 */
void doctor_menu(void);

/**
 * Display and handle admin menu
 */
void admin_menu(void);

/* ==================== Sub-Menus ==================== */

/**
 * Patient management sub-menu (for admin)
 */
void patient_management_menu(void);

/**
 * Quick actions menu for receptionist
 */
void quick_actions_menu(void);

/* ==================== Helper Functions ==================== */

/**
 * Display current date and time
 */
void display_datetime_header(void);

/**
 * Display role-specific header
 * @param role Current user role
 */
void display_role_header(UserRole role);

/**
 * Get role name string
 * @param role User role
 * @return Role name
 */
const char* get_role_name(UserRole role);

/**
 * Confirm exit
 * @return 1 if user confirms, 0 otherwise
 */
int confirm_exit(void);

#endif /* MENU_H */
