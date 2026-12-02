#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "booking.h"

Booking *all_bookings = NULL;
int total_bookings = 0;
int booking_limit = 0;
int lanes = 15;

/* ------------------- Internal helper functions ------------------- */

bool check_booking_id_exists(const int id)
{
	for (int i = 0; i < total_bookings; i++)
	{
		if (all_bookings[i].id == id)
		{
			return true;
		}
	}

	return false;
}

bool allocate_memory_for_bookings(size_t amount)
{
	Booking *tmp = realloc(all_bookings, amount * sizeof(*all_bookings));
	if (tmp == NULL)
	{
		printf("Could not allocate memory for more bookings.\n");
		return false;
	}

	all_bookings = tmp;
	booking_limit = amount;
	return true;
}

/* ------------------------ Main functions ------------------------- */

bool add_booking(const Booking *booking)
{
	if (check_booking_id_exists(booking->id, all_bookings, total_bookings))
	{
		printf("Booking already exists.\n");
		return false;
	}

	if (total_bookings == booking_limit && !allocate_memory_for_bookings(total_bookings * 2))
	{
		return false;
	}

	all_bookings[total_bookings].id = booking->id;
	all_bookings[total_bookings].customer_id = booking->customer_id;
	all_bookings[total_bookings].lane_number = booking->lane_number;
	strcpy(all_bookings[total_bookings].date, booking->date);
	strcpy(all_bookings[total_bookings].time, booking->time);
	all_bookings[total_bookings].player_count = booking->player_count;
	all_bookings[total_bookings].active = booking->active;

	total_bookings++;
	return true;
}

void print_booking(const Booking *booking)
{
	printf("\nBooking %d:   \n", booking->id);
	printf("ID       = %d\n", booking->id);
	printf("Customer = %d\n", booking->customer_id);
	printf("Lane     = %d\n", booking->lane_number);
	printf("Date     = %s\n", booking->date);
	printf("Time     = %s\n", booking->time);
	printf("Players  = %d\n", booking->player_count);
	printf("Active   = %s\n", booking->active ? "Yes" : "No");
}

void print_all_bookings(void)
{
	for (int i = 0; i < total_bookings; i++)
	{
		print_booking(&all_bookings[i]);
	}
}
