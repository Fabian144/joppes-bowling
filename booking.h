#ifndef BOOKING_H
#define BOOKING_H

#include <stdbool.h>

#define MAX_BOOKING_ID 999999
#define MAX_PLAYER_COUNT 6
#define MAX_DATE_STRING_LENGTH 10
#define MAX_TIME_STRING_LENGTH 11

typedef struct
{
	int id;
	int customer_id;
	int lane_number;
	char date[MAX_DATE_STRING_LENGTH + 1];
	char time[MAX_TIME_STRING_LENGTH + 1];
	int player_count;
	bool active;
} Booking;

extern Booking *all_bookings;
extern int total_bookings;
extern int lanes;

bool load_total_bookings(FILE *file);
bool load_bookings_from_file(const char *filename);
bool update_bookings_in_file(const char *filename);

bool check_booking_id_exists(const int id);
bool check_double_booking(const Booking *booking);
int get_booking_index_by_id(const int id);
int convert_time_to_int(char *time);
void extract_start_and_end_time(char *time, int arr[]);
bool allocate_memory_for_bookings(const size_t amount);

bool add_booking(const Booking *booking);
bool deactivate_booking(const int id);
bool update_booking_lane_number(const int id, const int new_lane);
bool update_booking_date(const int id, const char *new_date);
bool update_booking_time(const int id, const char *new_time);
bool update_booking_player_count(const int id, const int new_count);
void print_booking(const Booking *booking, const int index);
void print_all_bookings(void);
#endif