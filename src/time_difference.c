#include "time_difference/time_difference.h"

#include <stdio.h>

bool time_is_valid(const time_hms_t *time) {
  if (time == NULL)
    return false;

  return (time->hours >= 0 && time->hours <= 23) &&
         (time->minutes >= 0 && time->minutes <= 59) &&
         (time->seconds >= 0 && time->seconds <= 59);
}

int time_to_seconds(const time_hms_t *time) {
  if (time == NULL)
    return -1;

  return (time->hours * TIME_SECONDS_PER_HOUR) +
         (time->minutes * TIME_SECONDS_PER_MINUTE) + time->seconds;
}

void time_from_seconds(int total_seconds, time_hms_t *out_time) {
  if (out_time == NULL || total_seconds < 0)
    return;

  out_time->hours = total_seconds / TIME_SECONDS_PER_HOUR;
  total_seconds %= TIME_SECONDS_PER_HOUR;
  out_time->minutes = total_seconds / TIME_SECONDS_PER_MINUTE;
  out_time->seconds = total_seconds % TIME_SECONDS_PER_MINUTE;
}

void time_calculate_difference(const time_hms_t *start, const time_hms_t *end,
                               time_hms_t *out_difference) {
  if (start == NULL || end == NULL || out_difference == NULL)
    return;

  int start_sec = time_to_seconds(start);
  int end_sec = time_to_seconds(end);

  /* Wrap over to the nxt day if the end time is numerically smaller than the
   * start time */
  if (start_sec > end_sec)
    end_sec += TIME_SECONDS_PER_DAY;

  int diff_sec = end_sec - start_sec;
  time_from_seconds(diff_sec, out_difference);
}

void time_print_formatted(const time_hms_t *time) {
  if (time == NULL)
    return;
  printf("%02d:%02d:%02d\n", time->hours, time->minutes, time->seconds);
}
