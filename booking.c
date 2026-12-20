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
const char *bookings_scan_format = "ID: %d; Customer ID: %d; Lane number: %d; Date: %11[^;]; Time: %12[^;\n]; Player count: %d; Active: %s\n";
const char *bookings_print_format = "ID: %d; Customer ID: %d; Lane number: %d; Date: %s; Time: %s; Player count: %d; Active: %s\n";

bool load_total_bookings(FILE *file)
{
	int prel_total = 0;
	fscanf(file, total_bookings_format, &prel_total);

	if (prel_total >= booking_limit && !allocate_memory_for_bookings(prel_total * 2))
		return false;

	total_bookings = prel_total;
	return true;
}

bool load_bookings_from_file(const char *filename)
{
	FILE *file = fopen(filename, "r");
	if (file == NULL)
	{
		printf("Could not load bookings because the file %s does not exist or could not be read.\n", filename);
		return false;
	}

	if (!load_total_bookings(file))
		return false;

	int count = 0;
	char active_booking[6];
	while (fscanf(file,
								bookings_scan_format,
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
						bookings_print_format,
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

int get_booking_index_by_id(const int id)
{
	for (int i = 0; i < total_bookings; i++)
	{
		if (all_bookings[i].id == id)
			return i;
	}

	return -1;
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

int convert_time_to_int(char *time)
{
	char time_copy[sizeof(time)];
	strcpy(time_copy, time);

	for (size_t i = 2; i < strlen(time_copy); i++)
	{
		time_copy[i] = time_copy[i + 1];
	}

	int new_time = atoi(time_copy);

	return new_time;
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
			return true;
		}
	}

	return false;
}

bool update_booking_date(const int id, const char *new_date)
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
			strcpy(all_bookings[i].date, new_date);
			return true;
		}
	}

	return false;
}

bool update_booking_time(const int id, const char *new_time)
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
			strcpy(all_bookings[i].time, new_time);
			return true;
		}
	}

	return false;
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
			return true;
		}
	}

	return false;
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