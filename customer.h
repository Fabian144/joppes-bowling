#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <stdbool.h>

#define MAX_CUSTOMER_ID 999999
#define MAX_CUSTOMER_NAME_LENGTH 30
#define MAX_CUSTOMER_ADDRESS_LENGTH 100

typedef struct
{
	int id;
	char name[MAX_CUSTOMER_NAME_LENGTH + 1];
	char address[MAX_CUSTOMER_ADDRESS_LENGTH + 1];
	int total_games;
	bool regular;
} Customer;

extern Customer *all_customers;
extern int total_customers;

bool load_total_customers(FILE *file);
bool load_customers_from_file(const char *filename);
bool update_customers_in_file(const char *filename);

bool check_customer_id_exists(const int id);
int get_customer_index_by_id(const int id);
bool allocate_memory_for_customers(const size_t amount);

bool add_customer(const Customer *customer);
bool delete_customer(const int id);
bool update_customer_name(const int id, const char *new_name);
bool update_customer_address(const int id, const char *new_address);
bool update_customer_total_games(const int id, const int new_total);
void print_customer(const Customer *customer);
void print_all_customers(void);
Customer get_customer_by_id(const int id);
Customer get_customer_by_name(const char *name);
#endif