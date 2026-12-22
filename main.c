#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "booking.h"
#include "customer.h"
#include "safe_input.h"

void print_menu();
void print_booking_edit_menu();
void booking_date_input_process(char *buf);
void booking_time_input_process(char *buf);

int main(void)
{
	printf("\nWelcome to Joppes Bowling!\n");

	const char *customers_file = "customers.txt";
	const char *bookings_file = "bookings.txt";

	while (!load_customers_from_file(customers_file) || !load_bookings_from_file(bookings_file))
	{
		int retry = get_int("Press 1 to retry or 0 to exit: ", 0, 1);
		if (retry)
			continue;
		else
			return 1;
	}

	int user_choice;
	int run_program = true;

	while (run_program)
	{
		print_menu();
		user_choice = get_int("Enter choice: ", 0, 14);

		switch (user_choice)
		{
		case 1:
		{
			Customer new_customer;

			new_customer.id = total_customers == 0 ? 1 : all_customers[total_customers - 1].id + 1;
			get_string("Enter name: ", new_customer.name, MAX_CUSTOMER_NAME_LENGTH);
			get_string("Enter address: ", new_customer.address, MAX_CUSTOMER_ADDRESS_LENGTH);
			new_customer.total_games = 0;
			new_customer.regular = false;

			if (add_customer(&new_customer) && update_customers_in_file(customers_file))
			{
				printf("Customer added!\n");
				print_customer(&new_customer);
				break;
			}

			printf("The customer has not been added.\n");
			load_customers_from_file(customers_file);
			break;
		}
		case 2:
		{
			int id = get_int("Enter the id of the customer you want to delete: ", 1, MAX_CUSTOMER_ID);

			if (!check_customer_id_exists(id))
			{
				printf("Customer does not exist.\n");
				break;
			}

			delete_customer(id);

			if (update_customers_in_file(customers_file))
			{
				int customer_index = get_customer_index_by_id(id);
				printf("The customer %s has been deleted!\n", all_customers[customer_index].name);
				break;
			}

			printf("The customer has not been deleted.\n");
			load_customers_from_file(customers_file);
			break;
		}
		case 3:
			print_all_customers();
			break;
		case 4:
		{
			int search_id = get_int("Enter customer ID: ", 1, MAX_CUSTOMER_ID);

			Customer customer = get_customer_by_id(search_id);

			if (customer.id == search_id)
			{
				printf("We found the customer!\n");
				print_customer(&customer);
				break;
			}

			printf("We did not find the magic customer!\n");
			break;
		}
		case 5:
		{
			char search_name[MAX_CUSTOMER_NAME_LENGTH + 1];

			get_string("Enter customer name (case sensitive): ", search_name, MAX_CUSTOMER_NAME_LENGTH);
			Customer customer = get_customer_by_name(search_name);

			if (strstr(customer.name, search_name) != NULL)
			{
				printf("We found the customer!\n");
				print_customer(&customer);
				break;
			}

			printf("We did not find the magic customer!\n");
			break;
		}
		case 6:
		{
			char new_name[MAX_CUSTOMER_NAME_LENGTH + 1];
			int id = get_int("Enter customer ID: ", 1, MAX_CUSTOMER_ID);

			if (!check_customer_id_exists(id))
			{
				printf("Customer does not exist.\n");
				break;
			}

			get_string("Enter new name: ", new_name, MAX_CUSTOMER_NAME_LENGTH);
			update_customer_name(id, new_name);

			if (update_customers_in_file(customers_file))
			{
				int customer_index = get_customer_index_by_id(id);

				printf("The customers name has been changed!\n");
				print_customer(&all_customers[customer_index]);
				break;
			}

			printf("The customers name has not been changed.\n");
			load_customers_from_file(customers_file);
			break;
		}
		case 7:
		{
			char new_address[MAX_CUSTOMER_ADDRESS_LENGTH + 1];
			int id = get_int("Enter customer ID: ", 1, MAX_CUSTOMER_ID);

			if (!check_customer_id_exists(id))
			{
				printf("Customer does not exist.\n");
				break;
			}

			get_string("Enter new address: ", new_address, MAX_CUSTOMER_ADDRESS_LENGTH);
			update_customer_address(id, new_address);

			if (update_customers_in_file(customers_file))
			{
				int customer_index = get_customer_index_by_id(id);

				printf("The customers address has been changed!\n");
				print_customer(&all_customers[customer_index]);
				break;
			}

			printf("The customers address has not been changed.\n");
			load_customers_from_file(customers_file);
			break;
		}
		case 8:
		{
			int new_total_games;
			int id = get_int("Enter customer ID: ", 1, MAX_CUSTOMER_ID);

			if (!check_customer_id_exists(id))
			{
				printf("Customer does not exist.\n");
				break;
			}

			new_total_games = get_int("Enter new total games: ", 0, MAX_CUSTOMER_ID);
			update_customer_total_games(id, new_total_games);

			if (update_customers_in_file(customers_file))
			{
				int customer_index = get_customer_index_by_id(id);

				printf("The customers total games have been changed!\n");
				print_customer(&all_customers[customer_index]);
				break;
			}

			printf("The customers total games have not been changed.\n");
			load_customers_from_file(customers_file);
			break;
		}
		case 9:
		{
			Booking new_booking;

			new_booking.id = total_bookings == 0 ? 1 : all_bookings[total_bookings - 1].id + 1;
			new_booking.customer_id = get_int("Enter customer ID: ", 0, MAX_CUSTOMER_ID);

			if (!check_customer_id_exists(new_booking.customer_id))
			{
				printf("Customer does not exist.\n");
				break;
			}

			new_booking.lane_number = get_int("Enter lane number: ", 1, lanes);
			booking_date_input_process(new_booking.date);
			booking_time_input_process(new_booking.time);
			
			if (check_double_booking(&new_booking))
			{
				printf("A booking with the same date and time already exists.\n");
				break;
			}

			new_booking.player_count = get_int("Enter number of players: ", 1, MAX_PLAYER_COUNT);
			new_booking.active = true;

			if (add_booking(&new_booking) && update_bookings_in_file(bookings_file))
			{
				printf("Booking added!\n");
				print_booking(&new_booking, total_bookings - 1);
				break;
			}

			printf("The booking has not been added.\n");
			load_bookings_from_file(bookings_file);
			break;
		}
		case 10:
			print_all_bookings();
			break;
		case 11:
		{
			int search_id = get_int("Enter customer ID: ", 1, MAX_CUSTOMER_ID);
			int found = 0;

			for (int i = 0; i < total_bookings; i++)
			{
				if (all_bookings[i].customer_id == search_id)
				{
					print_booking(&all_bookings[i], i);
					found = 1;
				}
			}

			if (!found)
				printf("We did not find any bookings!\n");
			break;
		}
		case 12:
		{
			int search_lane = get_int("Enter lane number: ", 1, lanes);
			int found = 0;

			for (int i = 0; i < total_bookings; i++)
			{
				if (all_bookings[i].lane_number == search_lane)
				{
					print_booking(&all_bookings[i], i);
					found = 1;
				}
			}

			if (!found)
				printf("We did not find any bookings!\n");
			break;
		}
		case 13:
		{
			char search_date[MAX_DATE_STRING_LENGTH + 1];
			int found = 0;

			booking_date_input_process(search_date);

			for (int i = 0; i < total_bookings; i++)
			{
				if (strcmp(all_bookings[i].date, search_date) == 0)
				{
					print_booking(&all_bookings[i], i);
					found = 1;
				}
			};

			if (!found)
				printf("We did not find any bookings!\n");
			break;
		}
		case 14:
		{
			int user_choice;
			int run_menu = true;

			while (run_menu)
			{
				print_booking_edit_menu();
				user_choice = get_int("Enter choice: ", 0, 5);

				switch (user_choice)
				{
				case 1:
				{
					int id = get_int("Enter the id of the booking you want to deactivate: ", 1, MAX_BOOKING_ID);

					if (!check_booking_id_exists(id))
					{
						printf("Booking does not exist.\n");
						break;
					}

					if (deactivate_booking(id) && update_bookings_in_file(bookings_file))
					{
						int booking_index = get_booking_index_by_id(id);
						printf("The booking has been deactivated!\n");
						print_booking(&all_bookings[booking_index], booking_index);
						break;
					}

					printf("The booking has not been deactivated.\n");
					load_bookings_from_file(bookings_file);
					break;
				}
				case 2:
				{
					int new_lane;
					int id = get_int("Enter booking ID: ", 1, MAX_BOOKING_ID);

					if (!check_booking_id_exists(id))
					{
						printf("Booking does not exist.\n");
						break;
					}

					new_lane = get_int("Enter new lane number: ", 0, lanes);
					update_booking_lane_number(id, new_lane);

					if (update_bookings_in_file(bookings_file))
					{
						int booking_index = get_booking_index_by_id(id);

						printf("The bookings lane number has changed!\n");
						print_booking(&all_bookings[booking_index], booking_index);
						break;
					}

					printf("The bookings lane number has not been changed.\n");
					load_bookings_from_file(bookings_file);
					break;
				}
				case 3:
				{
					char new_date[MAX_DATE_STRING_LENGTH + 1];
					int id = get_int("Enter booking ID: ", 1, MAX_BOOKING_ID);

					if (!check_booking_id_exists(id))
					{
						printf("Booking does not exist.\n");
						break;
					}

					booking_date_input_process(new_date);

					if (update_booking_date(id, new_date) && update_bookings_in_file(bookings_file))
					{
						int booking_index = get_booking_index_by_id(id);

						printf("The bookings date has been changed!\n");
						print_booking(&all_bookings[booking_index], booking_index);
						break;
					}

					printf("The bookings date has not been changed.\n");
					load_bookings_from_file(bookings_file);
					break;
				}
				case 4:
				{
					char new_time[MAX_TIME_STRING_LENGTH + 1];
					int id = get_int("Enter booking ID: ", 1, MAX_BOOKING_ID);

					if (!check_booking_id_exists(id))
					{
						printf("Booking does not exist.\n");
						break;
					}

					booking_time_input_process(new_time);

					if (update_booking_time(id, new_time) && update_bookings_in_file(bookings_file))
					{
						int booking_index = get_booking_index_by_id(id);

						printf("The bookings time has been changed!\n");
						print_booking(&all_bookings[booking_index], booking_index);
						break;
					}

					printf("The bookings time has not been changed.\n");
					load_bookings_from_file(bookings_file);
					break;
				}
				case 5:
				{
					int new_player_count;
					int id = get_int("Enter booking ID: ", 1, MAX_BOOKING_ID);

					if (!check_booking_id_exists(id))
					{
						printf("Booking does not exist.\n");
						break;
					}

					new_player_count = get_int("Enter new player count: ", 1, MAX_PLAYER_COUNT);
					update_booking_player_count(id, new_player_count);

					if (update_bookings_in_file(bookings_file))
					{
						int booking_index = get_booking_index_by_id(id);

						printf("The bookings player count has been changed!\n");
						print_booking(&all_bookings[booking_index], booking_index);
						break;
					}

					printf("The bookings player count has not been changed.\n");
					load_bookings_from_file(bookings_file);
					break;
				}
				case 0:
					run_menu = false;
					break;
				default:
					printf("Invalid choice! Try again!\n");
					break;
				}
			}
			break;
		}
		case 0:
		{
			run_program = false;
			free(all_customers);
			break;
		}
		default:
			printf("Invalid choice! Try again!\n");
			break;
		}
	}

	return 0;
}

void print_menu()
{
	printf("\n1. Create a new customer\n");
	printf("2. Delete a customer\n");
	printf("3. Show all customers\n");
	printf("4. Search for a customer by ID\n");
	printf("5. Search for a customer by name\n");
	printf("6. Edit a customers name\n");
	printf("7. Edit a customers address\n");
	printf("8. Edit a customers total games\n");
	printf("-----------------------------------\n");
	printf("9. Add a booking\n");
	printf("10. Show all bookings\n");
	printf("11. Search for bookings by customer\n");
	printf("12. Search for bookings by lane\n");
	printf("13. Search for bookings by date\n");
	printf("14. Edit a booking\n");
	printf("-----------------------------------\n");
	printf("0. Quit\n\n");
}

void print_booking_edit_menu()
{
	printf("\n1. Deactivate a booking\n");
	printf("2. Edit a bookings lane number\n");
	printf("3. Edit a bookings date\n");
	printf("4. Edit a bookings time\n");
	printf("5. Edit a bookings player count\n");
	printf("0. Quit\n\n");
}

void booking_date_input_process(char *buf)
{
	int year = get_int("Enter booking year: ", 2027, 9999);
	int month = get_int("Enter booking month: ", 1, 12);
	int day = get_int("Enter booking day: ", 1, 31);
	snprintf(buf, MAX_DATE_STRING_LENGTH + 1, "%d-%d-%d", year, month, day);
}

void booking_time_input_process(char *buf)
{
	char start_time[6];
	char end_time[6];
	int converted_start_time = 0;
	int converted_end_time = 0;
	bool hour_apart = true;

	do
	{
		if (!hour_apart)
			printf("End and start time must be in the right format and exactly one hour apart.\n");

		get_string("Enter start time (HH:MM): ", start_time, (MAX_TIME_STRING_LENGTH + 1) / 2);
		get_string("Enter end time (HH:MM): ", end_time, (MAX_TIME_STRING_LENGTH + 1) / 2);

		converted_start_time = convert_time_to_int(start_time);
		converted_end_time = convert_time_to_int(end_time);
		hour_apart = converted_end_time - converted_start_time == 100;
	} while (!hour_apart);

	strcpy(buf, start_time);
	strcat(buf, "-");
	strcat(buf, end_time);
}