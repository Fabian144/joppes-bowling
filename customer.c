#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "customer.h"

#define MIN_TOTAL_GAMES_OF_REGULAR 10

Customer *all_customers = NULL;
int total_customers = 0;
int customer_limit = 0;

const char *total_customers_format = "Total customers: %d\n";
const char *customer_scan_format = "ID: %d; Name: %29[^;\n]; Address: %99[^;\n]; Games: %d; Regular: %s\n";
const char *customer_print_format = "ID: %d; Name: %s; Address: %s; Games: %d; Regular: %s\n";

bool load_total_customers(FILE *file)
{
	int prel_total = 0;
	fscanf(file, total_customers_format, &prel_total);

	if (prel_total >= customer_limit && !allocate_memory_for_customers(prel_total * 2))
		return false;

	total_customers = prel_total;
	return true;
}

bool load_customers_from_file(const char *filename)
{
	FILE *file = fopen(filename, "r");
	if (file == NULL)
	{
		printf("Could not load data from %s because the file does not exist or could not be read.\n", filename);
		return false;
	}

	if (!load_total_customers(file))
		return false;

	int count = 0;
	char regular_customer[6];
	while (fscanf(file,
								customer_scan_format,
								&all_customers[count].id,
								all_customers[count].name,
								all_customers[count].address,
								&all_customers[count].total_games,
								regular_customer) == 5)
	{
		if (strcmp(regular_customer, "Yes") == 0)
			all_customers[count].regular = true;
		else
			all_customers[count].regular = false;
		count++;
	}

	fclose(file);
	return true;
}

bool update_customers_in_file(const char *filename)
{
	FILE *file = fopen(filename, "w");
	if (file == NULL)
	{
		printf("Could not sync customer data because the file %s does not exist or could not be read.\n", filename);
		return false;
	}

	fprintf(file, "Total customers: %d\n", total_customers);
	for (int i = 0; i < total_customers; i++)
	{
		fprintf(file,
						customer_print_format,
						all_customers[i].id,
						all_customers[i].name,
						all_customers[i].address,
						all_customers[i].total_games,
						all_customers[i].regular ? "Yes" : "No");
	}

	fclose(file);
	return true;
}

bool check_customer_id_exists(const int id)
{
	for (int i = 0; i < total_customers; i++)
	{
		if (all_customers[i].id == id)
		{
			return true;
		}
	}

	return false;
}

int get_customer_index_by_id(const int id)
{
	for (int i = 0; i < total_customers; i++)
	{
		if (all_customers[i].id == id)
		{
			return i;
		}
	}

	return -1;
}

bool allocate_memory_for_customers(const size_t amount)
{
	Customer *tmp = realloc(all_customers, amount * sizeof(*all_customers));
	if (tmp == NULL)
	{
		printf("Could not allocate memory for more customers.\n");
		return false;
	}

	all_customers = tmp;
	customer_limit = amount;
	return true;
}

bool add_customer(const Customer *customer)
{
	if (check_customer_id_exists(customer->id))
	{
		printf("Customer already exists.\n");
		return false;
	}

	if (total_customers == customer_limit)
	{
		if (!allocate_memory_for_customers((total_customers > 0 ? total_customers : 5) * 2))
		{
			return false;
		}
	}

	all_customers[total_customers].id = customer->id;
	strcpy(all_customers[total_customers].name, customer->name);
	strcpy(all_customers[total_customers].address, customer->address);
	all_customers[total_customers].total_games = customer->total_games;
	all_customers[total_customers].regular = customer->regular;

	total_customers++;
	return true;
}

bool delete_customer(const int id)
{
	if (!check_customer_id_exists(id))
	{
		printf("Customer does not exist.\n");
		return false;
	}

	int customer_index = get_customer_index_by_id(id);

	for (int i = customer_index; i < total_customers - 1; i++)
	{
		all_customers[i] = all_customers[i + 1];
	}

	total_customers--;
	return true;
}

bool update_customer_name(const int id, const char *new_name)
{
	if (!check_customer_id_exists(id))
	{
		printf("Customer does not exist.\n");
		return false;
	}

	for (int i = 0; i < total_customers; i++)
	{
		if (all_customers[i].id == id)
		{
			strcpy(all_customers[i].name, new_name);
			return true;
		}
	}

	return false;
}

bool update_customer_address(const int id, const char *new_address)
{
	if (!check_customer_id_exists(id))
	{
		printf("Customer does not exist.\n");
		return false;
	}

	for (int i = 0; i < total_customers; i++)
	{
		if (all_customers[i].id == id)
		{
			strcpy(all_customers[i].address, new_address);
			return true;
		}
	}

	return false;
}

bool update_customer_total_games(const int id, const int new_total)
{
	if (!check_customer_id_exists(id))
	{
		printf("Customer does not exist.\n");
		return false;
	}

	Customer found_customer;

	for (int i = 0; i < total_customers; i++)
	{
		if (all_customers[i].id == id)
		{
			found_customer = all_customers[i];
			found_customer.total_games = new_total;
			found_customer.regular = found_customer.total_games >= MIN_TOTAL_GAMES_OF_REGULAR ? true : false;
			return true;
		}
	}

	return false;
}

void print_customer(const Customer *customer)
{
	printf("\nCustomer %d:   \n", customer->id);
	printf("ID      = %d\n", customer->id);
	printf("Name    = %s\n", customer->name);
	printf("Address = %s\n", customer->address);
	printf("Games   = %d\n", customer->total_games);
	printf("Regular = %s\n\n", customer->regular ? "Yes" : "No");
}

void print_all_customers(void)
{
	for (int i = 0; i < total_customers; i++)
	{
		print_customer(&all_customers[i]);
	}
}

Customer get_customer_by_id(const int id)
{
	for (int i = 0; i < total_customers; i++)
	{
		if (all_customers[i].id == id)
		{
			return all_customers[i];
		}
	}

	Customer c = {-1, "John Doe", "Void", -1, false};
	return c;
}

Customer get_customer_by_name(const char *name)
{
	for (int i = 0; i < total_customers; i++)
	{
		if (strstr(all_customers[i].name, name) != NULL)
		{
			return all_customers[i];
		}
	}

	Customer c = {-1, "John Doe", "Void", -1, false};
	return c;
}