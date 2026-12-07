#ifndef BOOKING_H
#define BOOKING_H

#include <stdbool.h>

#define MAX_PLAYER_COUNT 6
#define MAX_DATE_STRING_LENGTH 12
#define MAX_TIME_STRING_LENGTH 12

typedef struct
{
	int id;
	int customer_id;
	int lane_number;
	char date[12];
	char time[12];
	int player_count;
	bool active;
} Booking;

extern Booking *all_bookings;
extern int total_bookings;
extern int lanes;

bool check_booking_id_exists(const int id);
bool allocate_memory_for_bookings(size_t amount);
bool load_bookings_from_file(const char *filename);
bool update_bookings_in_file(const char *filename);
bool add_booking(const Booking *booking);
void print_booking(const Booking *booking, int index);
void print_all_bookings(void);
#endif