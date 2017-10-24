#include <dbus/dbus.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

#define SLEEP_TIME 1

#define NSEC_SEC 1000000000.0

const char *interface = "org.freedesktop.UPower";


void check(DBusError *err);
int  get_backlight(DBusConnection *conn, DBusError err);
int  get_maxbacklight(DBusConnection *conn, DBusError err);
void set_backlight(DBusConnection *conn, int value, DBusError err);

void breath(DBusConnection *conn, int time, DBusError err) {

  struct timespec in, out, up, tmp;
  double frac_part, int_part;


  double max = (double) get_maxbacklight(conn, err);
  printf("Max brightness: %.6f\n", max);

  frac_part = modf((1.5/max), &int_part);
  printf("Frac: %.6f\n", frac_part);
  printf("Int: %i\n", (int) int_part);

  in.tv_sec = (long int) int_part;
  in.tv_nsec = (long int) ceil(frac_part*NSEC_SEC);

  double d = ((frac_part + int_part)*NSEC_SEC)/2.0;

  up.tv_sec = 0;
  up.tv_nsec = (long int) ceil(d);

  out.tv_sec = (long int) 2*int_part;
  out.tv_nsec = 2*in.tv_nsec;

  printf("Time-out seconds: %ld\n", out.tv_sec);
  printf("Time-out nseconds: %ld\n", out.tv_nsec);

  int steps = (int) max;
  printf("Steps: %d\n", steps);
  int i, j, k;
  for(i = 0; i < time; i++) {

    for(j = 1; j < steps; j++) {
      set_backlight(conn, j, err);
      nanosleep(&up, &tmp);
      tmp.tv_sec = 0; tmp.tv_nsec = 0;
    }

    set_backlight(conn, steps, err);
    nanosleep(&out, &tmp);
    tmp.tv_sec = 0; tmp.tv_nsec = 0;

    for(k = steps; k >= 0; k--) {
      set_backlight(conn, k, err);
      nanosleep(&in, &tmp);
      tmp.tv_sec = 0; tmp.tv_nsec = 0;
    }
    set_backlight(conn, k, err);
    sleep(1); nanosleep(&out, &tmp);
    tmp.tv_sec = 0; tmp.tv_nsec = 0;
    printf("Finished %i @ %i\n",i,get_backlight(conn, err));
  }

}

int main() {
  DBusConnection *conn;
  DBusError err;

  int current_value;
  int new_value = SLEEP_TIME;

  dbus_error_init(&err);
  conn = dbus_bus_get(DBUS_BUS_SYSTEM, &err);
  check(&err);

  current_value = get_backlight(conn, err);
  printf("The current value is: %i\n", current_value);

  /* set_backlight(conn, new_value, err); */
  /* //  sleep(1); */
  /* set_backlight(conn, 0, err); */

  breath(conn, 10, err);

  return 0;
}

void set_backlight(DBusConnection *conn, int value, DBusError err) {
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
  check(&err);

  dbus_message_unref(msg);
}

int get_backlight(DBusConnection *conn, DBusError err) {
  DBusMessage *msg;
  DBusMessage *reply;
  int value;

  msg = dbus_message_new_method_call(interface,
                                     "/org/freedesktop/UPower/KbdBacklight",
                                     "org.freedesktop.UPower.KbdBacklight",
                                     "GetBrightness");

  reply = dbus_connection_send_with_reply_and_block(conn,
                                                    msg,
                                                    1000,
                                                    &err);
  check(&err);

  dbus_message_get_args(reply,
                        &err,
                        DBUS_TYPE_INT32, &value,
                        DBUS_TYPE_INVALID);

  dbus_message_unref(msg);
  dbus_message_unref(reply);

  return value;
}

int get_maxbacklight(DBusConnection *conn, DBusError err) {
  DBusMessage *msg;
  DBusMessage *reply;
  int value;

  msg = dbus_message_new_method_call(interface,
                                     "/org/freedesktop/UPower/KbdBacklight",
                                     "org.freedesktop.UPower.KbdBacklight",
                                     "GetMaxBrightness");

  reply = dbus_connection_send_with_reply_and_block(conn,
                                                    msg,
                                                    1000,
                                                    &err);
  check(&err);

  dbus_message_get_args(reply,
                        &err,
                        DBUS_TYPE_INT32, &value,
                        DBUS_TYPE_INVALID);

  dbus_message_unref(msg);
  dbus_message_unref(reply);

  return value;
}

void check(DBusError *err) {
  if (!dbus_error_is_set(err))
    return;
  puts(err->message);
  abort();
}
