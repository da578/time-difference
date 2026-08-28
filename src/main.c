#include "time_difference/time_difference.h"

#include <stdio.h>
#include <string.h>

/// @brief Prompts the user via standard input to enter time components.
///
/// Continuously prompts the user until three valid integers representing hours,
/// minutes, and seconds within valid 24-hour ranges are provided.
///
/// @param[in]  prompt_label Human-readable label indicating which time value is
/// requested.
///                          Must not be NULL.
/// @param[out] out_time     Destination structure where the parsed time is
/// stored.
///                          Must not be NULL.
static void prompt_time_input(const char *prompt_label, time_hms_t *out_time) {
  char buffer[128];

  while (1) {
    printf("%s", prompt_label);
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
      printf("Error: Failed to read input stream. Please try again.\n");
      continue;
    }

    /* Check for input truncation */
    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
      int ch = 0;
      while ((ch = getchar()) != '\n' && ch != EOF) {
      }
      printf("Error: Input too long! Enter hours (0-23), minutes (0-59), and "
             "seconds (0-59),\n");
      continue;
    }

    time_hms_t parsed_time = {0, 0, 0};
    if (sscanf(buffer, "%d %d %d", &parsed_time.hours, &parsed_time.minutes,
               &parsed_time.seconds) != 3) {
      printf("Invalid input! Enter the hour (0-23), minutes (0-59), and "
             "seconds (0-59): ");
      continue;
    }

    if (!time_is_valid(&parsed_time)) {
      printf("Invalid input! Enter the hour (0–23), minutes (0–59), and "
             "seconds (0–59): ");
      continue;
    }

    *out_time = parsed_time;
    break;
  }
}

/// @brief Main entry point of the time difference calculation application.
///
/// @param[in] argc Argument count (unused).
/// @param[in] argv Argument vector (unused).
///
/// @return 0 upon successful execution.
int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;

  time_hms_t start_time = {0, 0, 0};
  time_hms_t end_time = {0, 0, 0};
  time_hms_t difference_time = {0, 0, 0};

  prompt_time_input("Insert first time (hour minute second): ", &start_time);
  prompt_time_input("Insert second time (hour minute second): ", &end_time);

  time_calculate_difference(&start_time, &end_time, &difference_time);

  printf("Time difference: ");
  time_print_formatted(&difference_time);

  return 0;
}
