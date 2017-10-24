#define _POSIX_C_SOURCE 199309L
#include <dbus/dbus.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <argp.h>

// See LICENSE file for copyright and license details

/******************************************
 * CONFIGURATION
 *****************************************/

// Default 1.5, modify how long/short pauses are when breathing
#define PAUSE_MULTI 1.5

/******************************************
 * ARGUMENT PARSING
 *****************************************/

const char *argp_program_version = "flasher-0.1";
const char *argp_program_bug_address = "<caseyz@fastmail.jp>";
const char documentation[] =
   "flasher -- a minimal program for controlling the keyboard backlight";

struct arguments {
  int breathe;
  int get;
  int max;
  int set;
};

static struct argp_option options[] = {
  {"breathe",  'b', "val", 0, "Set the program to \"breathe\" the keyboard val times" },
  {"get",      'g', 0,     0, "Get the current brightness of the keyboard" },
  {"max",      'm', 0,     0, "Get the maximum brightness of the keyboard" },
  {"set",      's', "val", 0, "Set the current brightness to the value" },
  { 0 }
};

error_t parse_opt(int key, char *arg, struct argp_state *state);
const struct argp argp = { options, parse_opt, 0, documentation };

/******************************************
 * DBUS VARIABLES
 *****************************************/

const char *interface = "org.freedesktop.UPower";

DBusConnection *conn;
DBusError err;

/******************************************
 * MISC
 *****************************************/

#define NSEC_SEC 1000000000.0

typedef struct {
  struct timespec in;
  struct timespec hold_in;
  struct timespec out;
  struct timespec hold_out;
} Timing;

/******************************************
 * FUNCTIONS
 *****************************************/

// Initialize connection to the System bus
void init_connection();
// Call the given method and return the result (int only)
int get_value(char *method);
// Check if error has occured and abort if so
void check();

// General functions
// Functions for sending Kbd-backlight messages on the DBus
int  get_backlight();
int  get_maxbacklight();
void set_backlight(int value);

// nanosleep wrapper
void sleep_wrap(struct timespec time);

// Calculate the timings for "breath"
Timing get_timing();

// Attempts to cause the keyboard to take a "breath" using the given timings
void breath(Timing pauses);
