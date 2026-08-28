/// @file time_difference.h
/// @brief Time representation, conversion, and difference computation
/// interface.
///
/// This module provides data structures, validation routines, conversion
/// utilities, and difference calculations for 24-hour clock times across day
/// boundaries.

#ifndef TIME_DIFFERENCE_H
#define TIME_DIFFERENCE_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Compiler-level attribute definitions for strict API contracts */
#if defined(__STDC_VERSION__) && __STDC__VERSION__ >= 202311L
#define API_NODISCARD [[nodiscard]]
#elif defined(__GNUC__) || defined(__clang__)
#define API_NODISCARD __attribute__((warn_unused_result))
#else
#define API_NODISCARD
#endif

/// @brief Number of seconds in one standard minute.
#define TIME_SECONDS_PER_MINUTE (60)

/// @brief Number of seconds in one standard hour.
#define TIME_SECONDS_PER_HOUR (3600)

/// @brief Number of seconds in one standard 24-hour day.
#define TIME_SECONDS_PER_DAY (86400)

/// @brief Represents a time of day or duration broken down into hours, minutes,
/// and seconds.
typedef struct time_hms {
  int hours; ///< Hours component (0 to 23 for time of day, or non-negative for
             ///< duration).
  int minutes; ///< Minutes component (0 to 59).
  int seconds; ///< Seconds component (0 to 59).
} time_hms_t;

/// @brief Validates whether a time structure represents a valid 24-hour time of
/// day.
///
/// Ensures hours are within [0, 23], minutes within [0, 59], and seconds within
/// [0, 59].
///
/// @pre @p time must not be NULL.
///
/// @warning Passing a NULL pointer triggers undefined behaviour.
///
/// @param[in] time Pointer to the time structure to validate. Must not be NULL.
///
/// @return true if all components fall within valid 24-hour time ranges.
/// @return false if @p time is invalid or contains out-of-range values.
API_NODISCARD
bool time_is_valid(const time_hms_t *time);

/// @brief Converts a time structure into the equivalent total number of
/// seconds.
///
/// Computes total seconds as `(hours * 3600) + (minutes * 60) + seconds`.
///
/// @pre @p time must not be NULL and should contain valid non-negative
/// components.
///
/// @warning Passing a NULL pointer triggers undefined behaviour.
///
/// @param[in] time Pointer to the source time structure. Must not be NULL.
///
/// @return Total elapsed time in seconds.
/// @return -1 if @p time is NULL.
API_NODISCARD
int time_to_seconds(const time_hms_t *time);

/// @brief Converts a total number of seconds into its equivalent broken-down
/// time structure.
///
/// Decomposes @p total_seconds into hours, minutes, and seconds components.
///
/// @pre @p out_time must not be NULL.
/// @pre @p total_seconds must be non-negative.
///
/// @warning Passing a NULL pointer to @p out_time triggers undefined behaviour.
///
/// @param[in]  total_seconds Total time duration in seconds. Must be
/// non-negative.
/// @param[out] out_time      Destination structure where broken-down time is
/// stored. Must not be NULL.
void time_from_seconds(int total_seconds, time_hms_t *out_time);

/// @brief Calculates the elapsed duration between two points in time.
///
/// If @p start is chronologically later in the day than @p end, the calculation
/// assumes the end time occurs on the following day (wraps across the 24-hour
/// boundary).
///
/// @pre @p start, @p end, and @p out_difference must not be NULL.
/// @pre @p start and @p end must contain valid 24-hour clock values.
///
/// @warning Passing NULL pointers triggers undefined behaviour.
///
/// @param[in]  start          Starting time. Must not be NULL.
/// @param[in]  end            Ending time. Must not be NULL.
/// @param[out] out_difference Destination structure where the resulting
/// duration is stored.
///                            Must not be NULL.
///
/// @par Example
/// @code{.c}
/// time_hms_t start = { .hours = 23, .minutes = 30, .seconds = 0 };
/// time_hms_t end   = { .hours = 1,  .minutes = 15, .seconds = 0 };
/// time_hms_t diff  = {0};
///
/// time_calculate_difference(&start, &end, &diff);
/// time_print_formatted(&diff); // Output: 01:45:00
/// @endcode
void time_calculate_difference(const time_hms_t *start, const time_hms_t *end,
                               time_hms_t *out_difference);

/// @brief Prints a time structure to standard output in standard `HH:MM:SS`
/// format.
///
/// Formats hours, minutes, and seconds as two-digit zero-padded integers.
///
/// @pre @p time must not be NULL.
///
/// @warning Passing a NULL pointer triggers undefined behaviour.
///
/// @param[in] time Pointer to the time structure to display. Must not be NULL.
void time_print_formatted(const time_hms_t *time);

#ifdef __cplusplus
}
#endif

#endif /* TIME_DIFFERENCE_H */
