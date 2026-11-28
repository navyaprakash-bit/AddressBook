#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include<stddef.h>

void listContacts(AddressBook *addressBook) 
{
	// Sort contacts based on the chosen criteria

	int choice;

	printf("Sort contacts by : \n");
	printf("1. Name\n");
	printf("2. Phone\n");
	printf("3. Email\n");
	printf("Enter the choice \n");
	scanf("%d", &choice);

	int i, j;

	Contact temp;

	switch( choice)
	{
		case 1:
			{

				for( i = 0; i < addressBook -> contactCount - 1 ; i++)
				{
					for( j = i + 1; j < addressBook -> contactCount ; j++)
					{
						if( strcmp(addressBook -> contacts[i].name, addressBook -> contacts[j].name) > 0)

						{
							temp = addressBook -> contacts[i];
							addressBook -> contacts[i] = addressBook -> contacts[j];
							addressBook -> contacts[j] = temp;
						}
					}

				}
				for( i = 0; i < addressBook -> contactCount ; i++)
				{
					printf("%s %s %s\n", addressBook-> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
				}
			}
			break;

		case 2:
			{

				for( i = 0; i < addressBook -> contactCount - 1; i++)
				{
					for( j = i + 1; j < addressBook -> contactCount ; j++)
					{
						if( strcmp(addressBook -> contacts[i].phone, addressBook -> contacts[j].phone) > 0)

						{
							temp = addressBook -> contacts[i];
							addressBook -> contacts[i] = addressBook -> contacts[j];
							addressBook -> contacts[j] = temp;
						}
					}

				}
				for( i = 0; i < addressBook -> contactCount ;i++)
				{
					printf("%s %s %s\n", addressBook -> contacts[i].name , addressBook -> contacts[i].phone, addressBook -> contacts[i].email);

				}
			}
			break;

		case 3:
			{

				for( i = 0; i < addressBook -> contactCount - 1; i++)
				{
					for( j = i + 1; j < addressBook -> contactCount ; j++)
					{
						if( strcmp(addressBook -> contacts[i].email, addressBook -> contacts[j].email) > 0)

						{
							temp = addressBook -> contacts[i];
							addressBook -> contacts[i] = addressBook -> contacts[j];
							addressBook -> contacts[j] = temp;
						}
					}

				}
				for( i = 0; i < addressBook -> contactCount ; i++)
				{
					printf("%s %s %s\n", addressBook -> contacts[i].name, addressBook -> contacts[i].phone , addressBook -> contacts[i].email);
				}
			}
			break ;

		default :
			printf("Invalid Choice \n");
			break ;

	}
}

void initialize(AddressBook *addressBook) {
	addressBook ->contactCount = 0;
}

// Load contacts from file during initialization (After files)
//loadContactsFromFile(addressBook);




void saveAndExit(AddressBook *addressBook) {
	saveContactsToFile(addressBook); // Save contacts to file
	exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
	int flag;
	do
	{
		flag = 0;

		printf("Enter the name :");
		scanf(" %49[^\n]", addressBook -> contacts[addressBook -> contactCount].name);

		for( size_t i = 0; i < strlen(addressBook -> contacts[addressBook ->contactCount].name); i++)
		{
			if (!isalpha( addressBook -> contacts[addressBook ->contactCount].name[i]) && addressBook -> contacts[addressBook-> contactCount].name[i] != ' ' && addressBook -> contacts[addressBook -> contactCount].name[i] != '.')

			{
				printf("Invalid Input ! Please enter the name again");
				flag = 1;
				break;
			}
		}

	}while(flag == 1);

	do 
	{
		flag = 0;

		printf("Enter the phone number : ");
		scanf(" %10[^\n]", addressBook -> contacts[addressBook -> contactCount].phone);

		for( size_t i = 0; i < strlen(addressBook -> contacts[addressBook -> contactCount].phone) ; i++)
		{
			if(!isdigit(addressBook -> contacts[addressBook -> contactCount].phone[i]) || strlen(addressBook -> contacts[addressBook -> contactCount].phone) !=10)
			{
				printf("Inavlid Input ! Please enter a valid Phone number\n");
				flag = 1;
				break;
			}

		}
	}while(flag == 1);

	do
	{
		flag = 0;

		printf("Enter the email id : ");

		scanf(" %49[^\n]", addressBook -> contacts [addressBook -> contactCount].email);

		for( size_t i = 0; i <strlen(addressBook -> contacts [addressBook -> contactCount].email) ; i++)
		{
			if(!isalnum(addressBook -> contacts[addressBook -> contactCount].email[i]) && addressBook -> contacts[addressBook -> contactCount].email[i] != '@' && addressBook -> contacts [addressBook-> contactCount].email[i] != '.')	

			{

				printf("Invalid Input ! Please Enter a Valid Email Address");
				flag = 1;
				break;
			}

			if(isalpha(addressBook -> contacts[addressBook -> contactCount].email[i]))
			{
				if(!islower(addressBook -> contacts[addressBook -> contactCount].email[i]))
				{
					flag = 1;
					break;
				}
			}
		}

		int atfound = 0;

		for( size_t i = 0; i < strlen( addressBook -> contacts[addressBook -> contactCount].email); i++)
		{
			if(addressBook -> contacts[addressBook -> contactCount].email[i] == '@')
			{
				atfound = 1;
			}
		}
		if(atfound == 0)
		{
			flag = 1;
		}

		int len = strlen( addressBook -> contacts[addressBook -> contactCount].email);

		if(addressBook -> contacts[addressBook -> contactCount].email[len - 4 ] != '.' || addressBook -> contacts[addressBook -> contactCount].email[len - 3 ] != 'c' || addressBook -> contacts[addressBook -> contactCount].email[len - 2 ] != 'o'|| addressBook -> contacts[addressBook -> contactCount].email[len - 1 ] != 'm')
		{
			flag = 1;
		}

	}while(flag == 1);


	addressBook -> contactCount++;
}

void searchContact(AddressBook *addressBook) 
{
	/* Define the logic for search */

	int choice;
	printf("Search by :\n");
	printf(" 1. Name \n");
	printf(" 2. Phone \n");
	printf(" 3. Email ID \n");

	printf("Enter your choice \n");
	scanf("%d", &choice);

	switch(choice)
	{
		case 1:
			{
				char name[50];
				printf("Enter the name :");
				scanf(" %49[^\n]", name);

				int i, found = 0 ;

				for( i = 0; i < addressBook -> contactCount ; i++)
				{ 
					if(strcmp(name, addressBook -> contacts[i].name) == 0)
					{
						found = 1;						
						printf("%s %s %s\n", addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email); 
					}
				}

				if( found == 0)
				{
					printf(" Contact not found \n");
				}
			}
			break;

		case 2 :
			{
				char phone[20];

				printf("Enter the phone number :\n");
				scanf(" %11[^\n]", phone);

				int i, found = 0 ;

				for( i = 0; i < addressBook -> contactCount ; i++)
				{ 
					if(strcmp(phone, addressBook -> contacts[i].phone) == 0)
					{
						found = 1;
						printf("%s %s %s\n", addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email); 
					}
				}

				if ( found == 0)
				{
					printf(" Contact not found \n ");
				}
			}
			break;

		case 3 :
			{
				char email[50];

				printf("Enter the email ID :\n");
				scanf(" %49[^\n]", email);

				int i , found = 0;

				for( i = 0; i < addressBook -> contactCount ; i++)
				{ 
					if(strcmp(email, addressBook -> contacts[i].email) == 0)
					{	
						found = 1;
						printf("%s %s %s\n", addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email); 
					}
				}

				if ( found == 0)
				{
					printf("Contact not found \n");
				}
			}

			break ;
		default :
			printf("Invalid Choice \n");
			break ;

	}
}

void editContact(AddressBook *addressBook)
{
	char name[50];

	printf("Enter the name\n");
	scanf(" %49[^\n]", name);

	int i;
	int count = 0;
	int editIndex = -1;
	
	/* Search for matching names */
	for(i = 0; i < addressBook->contactCount; i++)
	{
		if(strcmp(name, addressBook->contacts[i].name) == 0)
		{
			count = 1;
			count++;
			editIndex = i;

			printf("Contact found : %s %s %s\n",
					addressBook->contacts[i].name,
					addressBook->contacts[i].phone,
					addressBook->contacts[i].email);
		}
	}

	/* No contact found */
	if(count == 0)
	{
		printf("Contact not found\n");
	}

	/* Only one contact found */
	else if(count == 1)
	{
		int editChoice;

		printf("What do you want to edit?\n");
		printf("1. Name\n");
		printf("2. Phone number\n");
		printf("3. Email ID\n");
		printf("Enter your choice: ");
		scanf("%d", &editChoice);

		switch(editChoice)
		{
			case 1:
				{
					char newName[50];
					int flag = 0;

					do
					{
						flag = 0;

						printf("Enter the new name: ");
						scanf(" %49[^\n]", newName);

						for(size_t i = 0; i < strlen(newName); i++)
						{
							if(!isalpha(newName[i]) &&
									newName[i] != ' ' &&
									newName[i] != '.')
							{
								printf("Invalid Input! Please enter the name again\n");
								flag = 1;
								break;
							}
						}

					} while(flag == 1);

					strcpy(addressBook->contacts[editIndex].name, newName);
				}
				break;

			case 2:
				{
					char newPhone[20];
					int flag = 0;

					do
					{
						flag = 0;

						printf("Enter the new phone number: ");
						scanf(" %19[^\n]", newPhone);

						if(strlen(newPhone) != 10)
						{
							flag = 1;
						}

						for(size_t i = 0; i < strlen(newPhone); i++)
						{
							if(!isdigit(newPhone[i]))
							{
								flag = 1;
								break;
							}
						}

						if(flag == 1)
						{
							printf("Invalid Input! Please enter a valid phone number\n");
						}

					} while(flag == 1);

					strcpy(addressBook->contacts[editIndex].phone, newPhone);
				}
				break;

			case 3:
				{
					char newEmail[50];
					int flag = 0;

					do
					{
						flag = 0;

						printf("Enter the new email id: ");
						scanf(" %49[^\n]", newEmail);

						for(size_t i = 0; i < strlen(newEmail); i++)
						{
							if(!isalnum(newEmail[i]) &&
									newEmail[i] != '@' &&
									newEmail[i] != '.')
							{
								printf("Invalid Input! Please enter a valid email address\n");
								flag = 1;
								break;
							}

							if(isalpha(newEmail[i]))
							{
								if(!islower(newEmail[i]))
								{
									flag = 1;
									break;
								}
							}
						}

						int atfound = 0;

						for(size_t i = 0; i < strlen(newEmail); i++)
						{
							if(newEmail[i] == '@')
							{
								atfound = 1;
							}
						}

						if(atfound == 0)
						{
							flag = 1;
						}

						int len = strlen(newEmail);

						if(len < 4 ||
								newEmail[len - 4] != '.' ||
								newEmail[len - 3] != 'c' ||
								newEmail[len - 2] != 'o' ||
								newEmail[len - 1] != 'm')
						{
							flag = 1;
						}

						if(flag == 1)
						{
							printf("Invalid Input! Please enter a valid email address\n");
						}

					} while(flag == 1);

					strcpy(addressBook->contacts[editIndex].email, newEmail);
				}
				break;

			default:
				printf("Invalid choice\n");
				break;
		}
	}

	/* Multiple contacts with the same name */
	else
	{
		int choice;
		int match = 0;

		printf("Multiple contacts found:\n");

		/* Display matching contacts */
		for(i = 0; i < addressBook->contactCount; i++)
		{
			if(strcmp(name, addressBook->contacts[i].name) == 0)
			{
				match++;

				printf("%d. %s %s %s\n",
						match,
						addressBook->contacts[i].name,
						addressBook->contacts[i].phone,
						addressBook->contacts[i].email);
			}
		}

		printf("Enter which contact to edit: ");
		scanf("%d", &choice);

		/* Find actual array index */
		match = 0;

		for(i = 0; i < addressBook->contactCount; i++)
		{
			if(strcmp(name, addressBook->contacts[i].name) == 0)
			{
				match++;

				if(match == choice)
				{
					editIndex = i;
					break;
				}
			}
		}

		if(editIndex == -1)
		{
			printf("Invalid contact choice\n");
		}
		else
		{
			int editChoice;

			printf("Selected contact: %s %s %s\n",
					addressBook->contacts[editIndex].name,
					addressBook->contacts[editIndex].phone,
					addressBook->contacts[editIndex].email);

			printf("What do you want to edit?\n");
			printf("1. Name\n");
			printf("2. Phone number\n");
			printf("3. Email ID\n");
			printf("Enter your choice: ");
			scanf("%d", &editChoice);

			switch(editChoice)
			{
				case 1:
					{
						char newName[50];
						int flag = 0;

						do
						{
							flag = 0;

							printf("Enter the new name: ");
							scanf(" %49[^\n]", newName);

							for(size_t j = 0; j < strlen(newName); j++)
							{
								if(!isalpha(newName[j]) &&
										newName[j] != ' ' &&
										newName[j] != '.')
								{
									printf("Invalid Input! Please enter the name again\n");
									flag = 1;
									break;
								}
							}

						} while(flag == 1);

						strcpy(addressBook->contacts[editIndex].name, newName);
					}
					break;

				case 2:
					{
						char newPhone[20];
						int flag = 0;

						do
						{
							flag = 0;

							printf("Enter the new phone number: ");
							scanf(" %19[^\n]", newPhone);

							if(strlen(newPhone) != 10)
							{
								flag = 1;
							}

							for(size_t j = 0; j < strlen(newPhone); j++)
							{
								if(!isdigit(newPhone[j]))
								{
									flag = 1;
									break;
								}
							}

							if(flag == 1)
							{
								printf("Invalid Input! Please enter a valid phone number\n");
							}

						} while(flag == 1);

						strcpy(addressBook->contacts[editIndex].phone, newPhone);
					}
					break;

				case 3:
					{
						char newEmail[50];
						int flag = 0;

						do
						{
							flag = 0;

							printf("Enter the new email id: ");
							scanf(" %49[^\n]", newEmail);

							for(size_t j = 0; j < strlen(newEmail); j++)
							{
								if(!isalnum(newEmail[j]) &&
										newEmail[j] != '@' &&
										newEmail[j] != '.')
								{
									flag = 1;
									break;
								}

								if(isalpha(newEmail[j]) &&
										!islower(newEmail[j]))
								{
									flag = 1;
									break;
								}
							}

							int atfound = 0;

							for(size_t j = 0; j < strlen(newEmail); j++)
							{
								if(newEmail[j] == '@')
								{
									atfound = 1;
								}
							}

							if(atfound == 0)
							{
								flag = 1;
							}

							int len = strlen(newEmail);

							if(len < 4 ||
									newEmail[len - 4] != '.' ||
									newEmail[len - 3] != 'c' ||
									newEmail[len - 2] != 'o' ||
									newEmail[len - 1] != 'm')
							{
								flag = 1;
							}

							if(flag == 1)
							{
								printf("Invalid Input! Please enter a valid email address\n");
							}

						} while(flag == 1);

						strcpy(addressBook->contacts[editIndex].email, newEmail);
					}
					break;

				default:
					printf("Invalid choice\n");
					break;
			}
		}
	}
}
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */

	char name[50];

	printf("Enter the name to delete: ");
	scanf(" %49[^\n]", name);

	int i;
	int count = 0;
	int deleteIndex = -1;

	/* Search for matching contacts */
	for(i = 0; i < addressBook->contactCount; i++)
	{
		if(strcmp(name, addressBook->contacts[i].name) == 0)
		{
			count++;
			deleteIndex = i;

			printf("%d. %s %s %s\n",
					count,
					addressBook->contacts[i].name,
					addressBook->contacts[i].phone,
					addressBook->contacts[i].email);
		}
	}

	/* No contact found */
	if(count == 0)
	{
		printf("Contact not found\n");
	}

	/* Only one contact found */
	else if(count == 1)
	{
		/* deleteIndex already contains the contact index */
	}

	/* Multiple contacts found */
	else
	{
		int choice;
		int match = 0;

		printf("Multiple contacts found.\n");
		printf("Enter which contact to delete: ");
		scanf("%d", &choice);

		match = 0;

		for(i = 0; i < addressBook->contactCount; i++)
		{
			if(strcmp(name, addressBook->contacts[i].name) == 0)
			{
				match++;

				if(match == choice)
				{
					deleteIndex = i;
					break;
				}
			}
		}

		if(deleteIndex == -1)
		{
			printf("Invalid choice\n");
			return;
		}
	}

	/* Shift contacts after the deleted contact */
	for(i = deleteIndex; i < addressBook->contactCount - 1; i++)
	{
		addressBook->contacts[i] = addressBook->contacts[i + 1];
	}

	/* Reduce contact count */
	addressBook->contactCount--;

	printf("Contact deleted successfully\n");
}


