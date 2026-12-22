#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "booking.h"
#include "customer.h"

Booking *all_bookings = NULL;
int total_bookings = 0;
int booking_limit = 0;
int lanes = 15;

const char *total_bookings_format = "Total bookings: %d\n";
const char *booking_scan_format = "ID: %d; Customer ID: %d; Lane number: %d; Date: %10[^;]; Time: %11[^;\n]; Player count: %d; Active: %5s\n";
const char *booking_print_format = "ID: %d; Customer ID: %d; Lane number: %d; Date: %s; Time: %s; Player count: %d; Active: %s\n";

bool load_bookings_from_file(const char *filename)
{
	FILE *file = fopen(filename, "r");
	if (file == NULL)
	{
		printf("Could not load bookings because the file %s does not exist or could not be read.\n", filename);
		return false;
	}

	int current_total = total_bookings;
	fscanf(file, total_bookings_format, &total_bookings);

	if (!allocate_memory_for_bookings(total_bookings * 2))
	{
		total_bookings = current_total;
		return false;
	}

	int count = 0;
	char active_booking[6];
	while (fscanf(file,
								booking_scan_format,
								&all_bookings[count].id,
								&all_bookings[count].customer_id,
								&all_bookings[count].lane_number,
								all_bookings[count].date,
								all_bookings[count].time,
								&all_bookings[count].player_count,
								active_booking) == 7)
	{
		if (strcmp(active_booking, "Yes") == 0)
			all_bookings[count].active = true;
		else
			all_bookings[count].active = false;
		count++;
	}

	fclose(file);
	return true;
}

bool update_bookings_in_file(const char *filename)
{
	FILE *file = fopen(filename, "w");
	if (file == NULL)
	{
		printf("Could not sync booking data because the file %s does not exist or could not be read.\n", filename);
		return false;
	}

	fprintf(file, "Total bookings: %d\n", total_bookings);
	for (int i = 0; i < total_bookings; i++)
	{
		fprintf(file,
						booking_print_format,
						all_bookings[i].id,
						all_bookings[i].customer_id,
						all_bookings[i].lane_number,
						all_bookings[i].date,
						all_bookings[i].time,
						all_bookings[i].player_count,
						all_bookings[i].active ? "Yes" : "No");
	}

	fclose(file);
	return true;
}

bool check_booking_id_exists(const int id)
{
	for (int i = 0; i < total_bookings; i++)
	{
		if (all_bookings[i].id == id)
			return true;
	}

	return false;
}

bool check_double_booking(const Booking *booking)
{
	for (int i = 0; i < total_bookings; i++)
	{
		const bool active_booking = all_bookings[i].active;
		const bool lane_matches = all_bookings[i].lane_number == booking->lane_number;

		if (active_booking && lane_matches)
		{
			const int date_matches = strcmp(all_bookings[i].date, booking->date);

			if (date_matches != 0)
				continue;

			int current_booking_times[2];
			int new_booking_times[2];

			extract_start_and_end_time(all_bookings[i].time, current_booking_times);
			extract_start_and_end_time(booking->time, new_booking_times);

			const bool time_set_earlier = new_booking_times[1] <= current_booking_times[0];
			const bool time_set_later = new_booking_times[0] >= current_booking_times[1];

			if (!time_set_earlier && !time_set_later)
				return true;
		}
	}

	return false;
}

int get_booking_index_by_id(const int id)
{
	for (int i = 0; i < total_bookings; i++)
	{
		if (all_bookings[i].id == id)
			return i;
	}

	return -1;
}

int convert_time_to_int(char *time)
{
	char time_copy[MAX_TIME_STRING_LENGTH + 1];
	strcpy(time_copy, time);

	for (size_t i = 2; i < strlen(time_copy); i++)
	{
		time_copy[i] = time_copy[i + 1];
	}

	int new_time = atoi(time_copy);
	return new_time;
}

bool extract_start_and_end_time(const char *time, int arr[])
{
	if (time == NULL || arr == NULL || strlen(time) != MAX_TIME_STRING_LENGTH)
	{
		printf("Could not extract start and end time because time is in wrong format or there is no array to store them in.\n");
		return false;
	}

	char start_time[6];
	char end_time[6];

	memcpy(start_time, time, 5);
	start_time[5] = '\0';
	memcpy(end_time, time + 6, 5);
	end_time[5] = '\0';

	const int start_time_int = convert_time_to_int(start_time);
	const int end_time_int = convert_time_to_int(end_time);

	arr[0] = start_time_int;
	arr[1] = end_time_int;
	return true;
}

bool allocate_memory_for_bookings(const size_t amount)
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

bool add_booking(const Booking *booking)
{
	if (check_booking_id_exists(booking->id))
	{
		printf("Booking already exists.\n");
		return false;
	}

	if (total_bookings == booking_limit)
	{
		if (!allocate_memory_for_bookings((total_bookings > 0 ? total_bookings : 5) * 2))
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

bool deactivate_booking(const int id)
{
	if (!check_booking_id_exists(id))
	{
		printf("Booking does not exist.\n");
		return false;
	}

	for (int i = 0; i < total_bookings; i++)
	{
		if (all_bookings[i].id == id)
		{
			if (!all_bookings[i].active)
			{
				printf("Booking is already inactive.\n");
				return false;
			}
			all_bookings[i].active = false;
		}
	}

	return true;
}

bool update_booking_lane_number(const int id, const int new_lane)
{
	if (!check_booking_id_exists(id))
	{
		printf("Booking does not exist.\n");
		return false;
	}

	for (int i = 0; i < total_bookings; i++)
	{
		if (all_bookings[i].id == id)
		{
			all_bookings[i].lane_number = new_lane;
		}
	}

	return true;
}

bool update_booking_date(const int id, const char *new_date)
{
	if (!check_booking_id_exists(id))
	{
		printf("Booking does not exist.\n");
		return false;
	}

	const int index = get_booking_index_by_id(id);
	Booking booking = all_bookings[index];
	strcpy(booking.date, new_date);

	if (check_double_booking(&booking))
	{
		printf("A booking with the same date and time already exists.\n");
		return false;
	}

	all_bookings[index] = booking;
	return true;
}

bool update_booking_time(const int id, const char *new_time)
{
	if (!check_booking_id_exists(id))
	{
		printf("Booking does not exist.\n");
		return false;
	}
	const int index = get_booking_index_by_id(id);
	Booking booking = all_bookings[index];
	strcpy(booking.time, new_time);

	if (check_double_booking(&booking))
	{
		printf("A booking with the same date and time already exists.\n");
		return false;
	}

	all_bookings[index] = booking;
	return true;
}

bool update_booking_player_count(const int id, const int new_count)
{
	if (!check_booking_id_exists(id))
	{
		printf("Booking does not exist.\n");
		return false;
	}

	for (int i = 0; i < total_bookings; i++)
	{
		if (all_bookings[i].id == id)
		{
			all_bookings[i].player_count = new_count;
		}
	}

	return true;
}

void print_booking(const Booking *booking, const int index)
{
	Customer customer = get_customer_by_id(booking->customer_id);

	printf("\nBooking %d:   \n", index + 1);
	printf("ID       = %d\n", booking->id);
	printf("Customer = %s (ID: %d)\n", customer.name, booking->customer_id);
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
		print_booking(&all_bookings[i], i);
	}
}