#include "flash.h"

// See LICENSE file for copyright and license details

/******************************************
 * DBUS HELPERS
 *****************************************/

// Initialize connection to System bus
void init_connection() {
  dbus_error_init(&err);
  conn = dbus_bus_get(DBUS_BUS_SYSTEM, &err);
  check();
}

// Generic function to get int32s from DBus
int get_value(char* method) {
  DBusMessage *msg;
  DBusMessage *reply;
  int value;

  msg = dbus_message_new_method_call(interface,
                                     "/org/freedesktop/UPower/KbdBacklight",
                                     "org.freedesktop.UPower.KbdBacklight",
                                     method);

  reply = dbus_connection_send_with_reply_and_block(conn,
                                                    msg,
                                                    1000,
                                                    &err);
  check();

  dbus_message_get_args(reply,
                        &err,
                        DBUS_TYPE_INT32, &value,
                        DBUS_TYPE_INVALID);
  check();

  dbus_message_unref(msg);
  dbus_message_unref(reply);

  return value;
}

// Error checking helper for DBus commands
void check() {
  if (!dbus_error_is_set(&err))
    return;
  puts((&err)->message);
  abort();
}

/******************************************
 * KEYBOARD HELPERS
 *****************************************/

// Set the backlight to the given value
void set_backlight(int value) {
  DBusMessage *msg;
  DBusMessageIter args;

  msg = dbus_message_new_method_call(interface,
                                     "/org/freedesktop/UPower/KbdBacklight",
                                     "org.freedesktop.UPower.KbdBacklight",
                                     "SetBrightness");

  dbus_message_iter_init_append(msg, &args);
  if (!dbus_message_iter_append_basic(&args,
                                      DBUS_TYPE_INT32,
                                      &value)) {
    fprintf(stderr, "Could not append argument to message\n");
    exit(1);
  }

  dbus_connection_send_with_reply_and_block(conn, msg, 1000, &err);
  check();

  dbus_message_unref(msg);
}

// Wrappers for getting values from DBus
int get_backlight() {
  return get_value("GetBrightness");
}

int get_maxbacklight() {
  return get_value("GetMaxBrightness");
}

// Simple wrapper for nanosleep
void sleep_wrap(struct timespec time) {
  struct timespec tmp;
  nanosleep(&time, &tmp);
}

// Get the timings to be passed into 'breath'... These numbers are weird.
// To increase/decrease timing modify 'PAUSE_MULTI' in the header-config section
Timing get_timing() {
  Timing ret;
  struct timespec in, hold_in, out, hold_out;

  double frac_part, int_part;

  double max = (double) get_maxbacklight();

  frac_part = modf((PAUSE_MULTI/max), &int_part);

  double d = ((frac_part + int_part)*NSEC_SEC)/2.0;

  in.tv_sec = (long int) int_part;
  in.tv_nsec = (long int) ceil(d);

  hold_in.tv_sec = (long int) 2*int_part;
  hold_in.tv_nsec = 2*in.tv_nsec;

  out.tv_sec  = (long int) int_part;
  out.tv_nsec = (long int) ceil(frac_part*NSEC_SEC);

  hold_out = hold_in;

  ret.in = in;
  ret.hold_in = hold_in;
  ret.out = out;
  ret.hold_out = hold_out;

  return ret;
}

// Increase the brightness of the keyboard and then decrease
// based off the given pause times.
void breath(Timing pauses) {

  int i;
  for(i = 0; i <= get_maxbacklight(); i++) {
    sleep_wrap(pauses.in);
    set_backlight(i);
  }

  sleep_wrap(pauses.hold_in);

  for(; i >= 0; i--) {
    set_backlight(i);
    sleep_wrap(pauses.out);
  }

  set_backlight(i);
  sleep_wrap(pauses.hold_out);
}

/******************************************
 * MAIN
 *****************************************/

// Option parser used  by argp
error_t parse_opt(int key, char *arg, struct argp_state *state) {
  struct arguments *arguments = state->input;

  switch (key) {
  case 'b':
    arguments->breathe = atoi(arg);
    break;
  case 'g':
    arguments->get = 1;
    break;
  case 'm':
    arguments->max = 1;
    break;
  case 's':
    arguments->set = atoi(arg);
    break;
  default:
    return ARGP_ERR_UNKNOWN;
  }
  return 0;
}

int main(int argc, char **argv) {

  struct arguments args;
  args.breathe = -1; // Default options
  args.get = 0;
  args.max = 0;
  args.set = -1;

  argp_parse (&argp, argc, argv, 0, 0, &args); // Parse

  init_connection(); // Initialize System DBus connection

  if(args.get)
    printf("Current value: %i\n", get_backlight());

  if(args.max)
    printf("Maximum value: %i\n", get_maxbacklight());

  if(args.set != -1)
    set_backlight(args.set);

  if(args.breathe != -1) {
    Timing t = get_timing();
    for(int i = 0; i < args.breathe; i++) {
      breath(t);
    }
  }

  return 0;
}
