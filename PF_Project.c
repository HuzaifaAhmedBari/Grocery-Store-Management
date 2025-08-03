#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include<windows.h>
#include<time.h>

#define start_of_product_id -61
#define start_of_product_name -53
#define start_of_product_quantity -23
#define start_of_product_price -12

char *Validation();
void Admin();
void Customer(char str[]);

void add();
void update();
void remove_product();
void display_products(char filename[]);
void display_bills();
void add_bill(char filename[]);
void update_bill(char filename[]);
void remove_bill(char filename[]);
int generate_bill(char filename[]);

void capitalize(char array[]);
int check_product_name (FILE *pf, char search_product_name[]);

int main()
{
	int i;
	char *str;
	do
	{
		str = Validation();
		system("cls");
		(strcmp(str, "Admin") == 0)? Admin() : (strcmp(str, "0") == 0)? printf("\n\n\tExiting") : Customer(str);
	}while(strcmp(str, "0") != 0);
	
	for(i = 0; i < 7; i++)
	{
		printf(".");
		Sleep(150);
	}
	
	return 0;	
}
char *Validation()
{
	system("color 0F");
	static struct User
	{
		char name[101];
		char pass[101];
	}user, found;
	
	int choice, len, i, flag = 0;
	FILE *pf;
	do
	{
		printf("\tACCOUNT LOGIN\n");
		printf("\n1.Sign In\n(For Admin Panel use Username Admin)\n2.Sign Up\n3.Exit");
		printf("\nEnter Your Choice (1-3) : ");

		while(scanf("%d", &choice) == 0)
		{
			while(getchar() != '\n');
			printf("\aInvalid Input, Please Enter A Number");
			printf("\nEnter Your Choice (1-3) : ");
		}
		fflush(stdin);
		
		switch(choice)
		{
			case 1:
				pf = fopen("Accounts.bin", "rb");
				getchar();
				printf("\nEnter Your Username : ");
				while(fgets(user.name, 100, stdin))
				{
					len = strlen(user.name);
					user.name[len-1] = '\0';
					if(len-1 < 4 || len-1 > 50)
					{
						printf("\n\aUsername Should be Smaller than 51 and Greater than 4 Characters Long\n");
						printf("\nEnter Your Username : ");
						continue;
					}
					break;
				}
				
				while(fread(&found, sizeof(struct User), 1, pf))
				{
					if(strcmp(user.name, found.name) == 0)
					{
						flag = 1;
						break;
					}
				}
				
				if (flag == 0)
				{
					printf("\n\aNo Account with Username %s", user.name);
					Sleep(1700);
					system("cls");
					break;
				}
				
				i = 0;
				printf("Enter Your Password : ");
				while(fgets(user.pass, 100, stdin))
				{
					len = strlen(user.pass);
					user.pass[len-1] = '\0';
					if(i == 4)
					{
						printf("\n\aIncorrect Password Input 5 times, Please Try Again Later");
						Sleep(1700);
						system("cls");
						break;
					}
					
					if(strcmp(user.pass, found.pass) == 0)
					{
						break;
					}
					printf("\aIncorrect, Enter Your Password Again : ");
					i++;
				}
				if(i == 4)
				{
					fclose(pf);
					break;
				}
				
				fclose(pf);
				return user.name;
			case 2:
				pf = fopen("Accounts.bin", "ab+");
				getchar();
				printf("\nEnter New Username : ");
				while(fgets(user.name, 100, stdin))
				{
					flag = 0;
					len = strlen(user.name);
					user.name[len-1] = '\0';
					if(len-1 < 4 || len-1 > 50)
					{
						printf("\n\aUsername Should be Smaller than 51 and Greater than 4 Characters Long\n");
						printf("\nEnter Your Username : ");
						continue;
					}
					if(strcasecmp(user.name, "Admin") == 0 || strstr(user.name, "Admin") != NULL)
					{
						printf("\n\aThe Keyword Admin is reserved for the Admin account, You Cannot Create An Account with the Username Admin\n");
						printf("\nEnter Your Username : ");
						continue;
					}
					rewind(pf);
					while(fread(&found, sizeof(struct User), 1, pf))
					{
						if(strcmp(user.name, found.name) == 0)
						{
							flag = 1;
							break;
						}
					}
					if(flag == 1)
					{
						printf("\n\aAccount with Username %s already Exists\n", user.name);
						printf("\nEnter Your Username : ");
						continue;
					}
					break;
				}
				
				printf("Enter New Password : ");
				while(fgets(user.pass, 100, stdin))
				{
					len = strlen(user.pass);
					user.pass[len-1] = '\0';
					if(len-1 < 4)
					{
						printf("\nPassword Should be Atleast 4 Characters Long\n");
						printf("\nEnter Your Password : ");
						continue;
					}
					break;
				}
				
				fwrite(&user, sizeof(struct User), 1, pf);
				printf("\nThe New Account with Username %s has been Created", user.name);
				Sleep(1700);
				system("cls");
				
				fclose(pf);
				return user.name;
			case 3:
				return "0";
			default:
				printf("\n\aInvalid Choice, PLease Select Again\n");
				Sleep(900);
				system("cls");
		}
	}while(choice!=3);

}
void Admin()
{
	system("color 0B");
	int choice, i;
	printf("\n\n\tWELCOME TO THE ADMIN PANEL\n");
	printf("\t    Loading");
	for(i = 0; i < 10; i++)
	{
		printf(".");
		Sleep(150);
	}
	Sleep(500);
	system("cls");

	FILE *pf = fopen("Products.txt", "r");
	if(pf == NULL)
	{
		FILE *pfopen = fopen("Products.txt", "w");
		fprintf(pfopen, "============================================================\n");  //60    //8,30,8,3,10 = 59
		fprintf(pfopen, " ID         Product Name            Quantity     Price      \n");
		fprintf(pfopen, "============================================================\n\n");
		
		fclose(pfopen);
	}
	
	fclose(pf);
	printf("\tGrocery Management System (ADMIN)\n");
	do
	{
		printf("\n1.Add New Product\n2.Update Existing Product\n3.Delete Existing Product\n4.Display All Products\n5.View Customers' Bill\n6.Exit");
		printf("\nEnter Your Choice (1-6) : ");

		while(scanf("%d", &choice) == 0)
		{
			while(getchar() != '\n');
			printf("\aInvalid Input, Please Enter A Number");
			printf("\nEnter Your Choice (1-6) : ");
		}
		fflush(stdin);
		
		switch(choice)
		{
			case 1:
				add();
				break;
			case 2:
				update();
				break;
			case 3:
				remove_product();
				break;
			case 4:
				display_products("Products.txt");
				break;
			case 5:
				display_bills();
				break;
			case 6:
				system("cls");
				printf("\n\n\n\tExiting Admin Panel");
				for(i = 0; i < 9; i++)
				{
					printf(".");
					Sleep(150);
				}
				Sleep(500);
				break;
			default:
				printf("\n\aInvalid Choice, PLease Select Again\n");
		}
	}while(choice!=6);
	system("cls");
}
void Customer(char *str)
{
	system("color 0E");
	int choice, i, generated;
	char exit;
	char filename[250];
	char buffer[51];
	
	time_t currentTime;
    time(&currentTime);

    struct tm *localTime = localtime(&currentTime);

    strftime(buffer, 50, " %d-%m-%Y %I-%M-%S %p", localTime);
	
	printf("\n\n\tWELCOME %s\n", str);
	printf("\t  Loading");
	for(i = 0; i < 10; i++)
	{
		printf(".");
		Sleep(150);
	}
	Sleep(500);
	system("cls");

	strcpy(filename, str);
	strcat(filename, buffer);
	strcat(filename, ".txt");

	FILE *fp = fopen(filename, "r");
	if(fp == NULL)
	{
		FILE *fpopen = fopen(filename, "w");
		fprintf(fpopen, "============================================================\n");  //60    //8,30,8,3,10 = 59
		fprintf(fpopen, " ID         Product Name            Quantity     Price      \n");
		fprintf(fpopen, "============================================================\n\n");
		fclose(fpopen);
	}
	
	fclose(fp);
	printf("\tGrocery Management System (%s)\n", str);
	do
	{
		printf("\n1.Add Product To The Bill\n2.Update Quantity of Product In Bill\n3.Delete Product In Bill\n4.Display All Products\n5.Generate Bill\n6.Exit");
		printf("\nEnter Your Choice (1-6) : ");

		while(scanf("%d", &choice) == 0)
		{
			while(getchar() != '\n');
			printf("\aInvalid Input, Please Enter A Number");
			printf("\nEnter Your Choice (1-6) : ");
		}
		fflush(stdin);
		
		switch(choice)
		{
			case 1:
				add_bill(filename);
				break;
			case 2:
				update_bill(filename);
				break;
			case 3:
				remove_bill(filename);
				break;
			case 4:
				display_products("Products.txt");
				break;
			case 5:
				generated = generate_bill(filename);
				if(generated == 0)
				{
					break;
				}
				else
				{
					getchar();
					printf("\nEnter Any key to Exit the Customer Panel : ");
					getchar();
					choice = 6;
				}
			case 6:
				fp = fopen(filename, "r");
				fseek(fp, 188, SEEK_SET);
				if(fgets(buffer, 250, fp) == NULL)
					choice = 6;
				else if(generated == 0)
				{
					printf("\nYou are about to Exit without Saving the Bill, Do You Want to Continue Without Saving (Y/N) : ");
					exit = getc(stdin);
					while(exit != 'Y' && exit != 'y' && exit != 'N' && exit != 'n')
					{
						fflush(stdin);
						printf("Enter Either 'Y' or 'N' : ");
						exit = getc(stdin);
					}
					
					if(exit == 'N' || exit == 'n')
					{
						choice  = 0;
						break;
					}
					else
					{
						remove(filename);
					}
				}
				system("cls");
				printf("\n\n\n\tGoodBye %s", str);
				for(i = 0; i < 9; i++)
				{
					printf(".");
					Sleep(150);
				}
				Sleep(500);
				break;
			default:
				printf("\n\aInvalid Choice, PLease Select Again\n");
		}
	}while(choice!=6);
	system("cls");
}
void add()
{
	FILE *pf = fopen("Products.txt", "a+");
	
	static int id = 1000;
	int len, id_check, i, flag=0;
	
	fseek(pf, start_of_product_id, SEEK_END);
	if(fscanf(pf, "%d", &id_check) != 0)
	{
		id = id_check;
		id++;
	}

	char product_name[35];
	int product_quantity;
	double product_price;
	
	printf("\nEnter the Product Name : ");
	fgets(product_name, 34, stdin);
	len = strlen(product_name);
	
	while(len > 31 || len < 1 || isdigit(product_name[0]) != 0)
	{
		fflush(stdin);
			printf("\nProduct cannot be Empty or longer than 30 characters, and cannot begin with a Number, Enter the Product Name : ");
			fgets(product_name, 34, stdin);
			len = strlen(product_name);
	}

	product_name[len-1] = '\0';
	
	capitalize(product_name);
	
	int product_name_exists = check_product_name(pf, product_name);
	if(product_name_exists != 0)
	{
		printf("\n\aA Product with the Name %s already Exists\n", product_name);
		fclose(pf);
		return;
	}
	
	fseek(pf, 0, SEEK_END);
	
	printf("Enter Quantity of %s : ", product_name);
	while(scanf("%d", &product_quantity) == 0 || product_quantity < 0 || product_quantity > 99999999)
	{
		while(getchar() != '\n');
		printf("Please, Enter the Quantity of The Product between 0 and 99,999,999 : ");
	}
	
	printf("Enter Price of %s : ", product_name);
	while(scanf("%lf", &product_price) == 0 || product_price < 0 || product_price > 99999999.99)
	{
		while(getchar() != '\n');
		printf("Please, Enter the Price of The Product between 0 and 99,999,999.99 : ");
	}
			
	fprintf(pf, "%-8d", id);
	fprintf(pf, "%-30s", product_name);
	fprintf(pf, "%-8d", product_quantity);
	fprintf(pf, "Rs:%-10.2lf", product_price);
	fprintf(pf, "\n");
	
	printf("\nThe Product %s has been Added Successfully\n", product_name);
	fclose(pf);
}
void update()
{
	int choice, len, product_name_exists, line_number = 0;
	char update_line[31];
	char buffer[250];
	char new_product_name[35];
	int new_product_quantity;
	double new_product_price;
	
	FILE *pf = fopen("Products.txt", "r+");
	
	printf("\nEnter the Id or Name of the Product You Want to Update : ");
	fgets(update_line, 30, stdin);
	len = strlen(update_line);
	update_line[len-1] = '\0';
	
	capitalize(update_line);
	
	product_name_exists = check_product_name(pf, update_line);
	if(product_name_exists == 0)
	{
		printf("\n\aNo Such Product Exists\n");
		fclose(pf);
		return;
	}
	
	printf("\n1.Change Name of Product\n2.Change Quantity of Product\n3.Change Price of Product");
	printf("\nEnter Your Choice (1-3) : ");

	while(scanf("%d", &choice) == 0)
	{
		while(getchar() != '\n');
		printf("\aInvalid Input, Please Enter A Number");
		printf("\nEnter Your Choice (1-3) : ");
	}
	fflush(stdin);
	
	fseek(pf, 188, SEEK_SET);
	
	switch(choice)
	{
		case 1:
			printf("\nEnter The New Name Of the Product : ");
			fgets(new_product_name, 34, stdin);
			len = strlen(new_product_name);
			while(len > 31 || len < 1  || isdigit(new_product_name[0]) != 0)
			{
				fflush(stdin);
				printf("\nProduct cannot be Empty or longer than 30 characters, and cannot begin with a Number, Enter the Product Name : ");
				fgets(new_product_name, 34, stdin);
				len = strlen(new_product_name);
			}
			new_product_name[len-1] = '\0';
			
			capitalize(new_product_name);
			
			product_name_exists = check_product_name(pf, new_product_name);
			if(product_name_exists != 0)
			{
				printf("\n\aA Product With The Name Already Exists\n");
				fclose(pf);
				return;
			}
			
			product_name_exists = check_product_name(pf, update_line);
			fseek(pf, 188, SEEK_SET);
			
			while(fgets(buffer, 250, pf) != NULL)
			{
				line_number++;
				if(product_name_exists == line_number)
				{
					break;
				}
			}
			
			fseek(pf, start_of_product_name, SEEK_CUR);  //10+3+8+30
			fprintf(pf, "%-30s", new_product_name);
			fclose(pf);
		
			break;
		case 2:
			printf("\nEnter The New Quantity Of The Product : ");
			while(scanf("%d", &new_product_quantity) == 0 || new_product_quantity < 0 || new_product_quantity > 99999999)
			{
				while(getchar() != '\n');
				printf("\aPlease, Enter the New Quantity of The Product between 0 and 99,999,999 : ");
			}
			
			while(fgets(buffer, 250, pf) != NULL)
			{
				line_number++;
				if(product_name_exists == line_number)
				{
					break;
				}
			}
			
			fseek(pf, start_of_product_quantity, SEEK_CUR);
			fprintf(pf, "        ");
			fseek(pf, -8, SEEK_CUR);
			fprintf(pf, "%d", new_product_quantity);
			
			fclose(pf);
			break;
		case 3:
			printf("\nEnter the New Price of The Product : ");
			while(scanf("%lf", &new_product_price) == 0 || new_product_price < 0 || new_product_price > 99999999.99)
			{
				while(getchar() != '\n');
				printf("\aPlease, Enter the New Price of The Product between 0 and 99,999,999.99 : ");
			}
			
			while(fgets(buffer, 250, pf) != NULL)
			{
				line_number++;
				if(product_name_exists == line_number)
				{
					break;
				}
			}
			
			fseek(pf, start_of_product_price, SEEK_CUR);
			fprintf(pf, "          ");
			fseek(pf, -10, SEEK_CUR);
			fprintf(pf, "%-10.2lf", new_product_price);
			
			fclose(pf);
			break;
		default:
			printf("Invalid Choice");
	}
	printf("\nThe Product has been Updated Successfully\n");
}
void remove_product()
{
	char *file_name = "Products.txt";
	int line_number = 0;
	char buffer[250];
	char remove_line[31];
	
	FILE *pf = fopen(file_name, "r");
	FILE *pfnew = fopen("Temp.txt", "w");
	
	if (pf == NULL)
	{
		printf("\n\aThe File of Products does not Exist\n");
		fclose(pfnew);
		remove("Temp.txt");
		return;
	}
	
	printf("\nEnter the ID or Name of the Product You Want To Remove : ");
	fgets(remove_line, 30, stdin);
	int len = strlen(remove_line);
	remove_line[len-1] = '\0';
	
	capitalize(remove_line);
	
	int product_name_exists = check_product_name(pf, remove_line);
	if(product_name_exists == 0)
	{
		printf("\n\aNo such Product Exists\n");
		fclose(pf);
		fclose(pfnew);
		remove("Temp.txt");
		return;
	}
	
	fseek(pf, 188, SEEK_SET);
	
	fprintf(pfnew, "============================================================\n");  //60     //8,30,8,3,10 = 59
	fprintf(pfnew, " ID         Product Name            Quantity     Price      \n");
	fprintf(pfnew, "============================================================\n\n");
	
	while (fgets(buffer, 250, pf) != NULL)
	{
		line_number++;
		if(line_number != product_name_exists)
		{
			fprintf(pfnew, "%s", buffer);
		}
	}
	
	fclose(pf);
	fclose(pfnew);
	
	if(remove(file_name) == 0 && rename("Temp.txt", file_name) == 0)
		printf("\nThe Product has been Deleted Successfully\n");
	else
		perror("\n\aFailed");
}
void display_products(char filename[])
{
	char buffer[251];
	FILE *pf = fopen(filename, "r");
	if(pf == NULL)
	{
		printf("\n\aThe File does not exist\n");
		return;
	}
	fseek(pf, 188, SEEK_SET);
	if(fgets(buffer, 250, pf) == NULL)
	{
		printf("\n\aThe File does not exist\n");
		return;
	}
	system("cls");
	rewind(pf);
	
	while (fgets(buffer, 250, pf) != NULL)
	{
		printf("%s", buffer);
	}
	printf("\n");
	
	fclose(pf);
}
void display_bills()
{
	int choice, len, line_number = 0;
	char buffer[251];
	char *filename = NULL;
	FILE *pf = fopen("Bills.txt", "r");
	if(pf == NULL)
	{
		printf("\n\aNo Customers Bill\n");
		return;
	}
	system("cls");
	printf("\n");
	while(fgets(buffer, 250, pf) != NULL)
	{
		printf("%s", buffer);
	}
	printf("\n");
	printf("Enter the Line Number of the Customer whose Bill You Want to View : ");
	while(scanf("%d", &choice) == 0 || choice <= 0)
	{
		while(getchar() != '\n');
		printf("Enter A Valid Line Number of the Customer whose Bill You Want to View : ");
	}
	rewind(pf);
	while(fgets(buffer, 250, pf) != NULL)
	{
		line_number++;
		if(line_number == choice)
		{
			filename = buffer;
			break;
		}
	}
	if(line_number != choice)
	{
		printf("\n\aNo Customer Record at line %d\n", choice);
		fclose(pf);
		return;
	}
	filename = strchr(filename, ' ') + 1;
	
	len = strlen(filename);
	*(filename+len-1) = '.';
	strcat(filename, "txt");
	display_products(filename);
	fclose(pf);
}
void add_bill(char filename[])
{
	FILE *pf = fopen("Products.txt", "r+");
	FILE *fp = fopen(filename, "a+");
	
	char product_name[31];
	char buffer[251];
	int line_number = 0, product_quantity, quantity, new_quantity;
	double product_price, price;
	
	printf("\nEnter the ID or Name of the Product You want to Purchase : ");
	fgets(product_name, 30, stdin);
	int len = strlen(product_name);
	product_name[len-1] = '\0';
	
	capitalize(product_name);
	
	int exists_in_products = check_product_name(pf, product_name);
	int exists_in_bill = check_product_name(fp, product_name);
	
	if(exists_in_products == 0)
	{
		printf("\n\aThe Product does not Exist; hence, cannot be purchased\n");
		fclose(pf);
		return;
	}
	if(exists_in_bill != 0)
	{
		printf("\n\aThe Product already Exists in the Bill\n");
		fclose(pf);
		return;
	}
	
	fseek(pf, 188, SEEK_SET);
	while(fgets(buffer, 250, pf) != NULL)
	{
		line_number++;
		if(line_number == exists_in_products)
		{
			fseek(pf, start_of_product_quantity, SEEK_CUR);
			fscanf(pf, "%d", &product_quantity);
			break;
		}
	}
	if(product_quantity == 0)
	{
		printf("\n\aThis Product is currently not Available\n");
		return;
	}
	
	fseek(pf, 0, SEEK_END);
	
	printf("Enter Quantity You Want to Purchase: ");
	while(scanf("%d", &quantity) == 0 || quantity < 0 || quantity > product_quantity)
	{
		while(getchar() != '\n');
		printf("Please, Enter the Quantity between 1 and %d : ", product_quantity);
	}
	
	new_quantity = product_quantity - quantity;
	
	fseek(pf, 188, SEEK_SET);
	line_number = 0;
	while(fgets(buffer, 250, pf) != NULL)
	{
		line_number++;
		if(line_number == exists_in_products)
		{
			fseek(pf, start_of_product_quantity, SEEK_CUR);
			fprintf(pf, "        ");
			fseek(pf, -8, SEEK_CUR);
			fprintf(pf, "%-8d", new_quantity);
			break;
		}
	}
	
	fseek(fp, 0, SEEK_END);
	fprintf(fp, "%.38s", buffer);
	
	fprintf(fp, "%-8d", quantity);
	
	char *str = strstr(buffer, "Rs:");
	fprintf(fp, "%s", str);
	
	printf("\nThe Product has been Added Successfully in the Bill\n");
	fclose(pf);
	fclose(fp);
}
void update_bill(char filename[])
{
	int choice, exists_in_bill, exists_in_products, old_quantity, bill_quantity, product_quantity, quantity, new_quantity, line_number = 0;
	char update_line[31];
	char buffer[251];
	
	FILE *pf = fopen("Products.txt", "r+");
	FILE *fp = fopen(filename, "r+");
	
	printf("\nEnter the Id or Name of the Product You Want to Update Quantity of : ");
	fgets(update_line, 30, stdin);
	int len = strlen(update_line);
	update_line[len-1] = '\0';
	
	capitalize(update_line);
	
	exists_in_bill = check_product_name(fp, update_line);
	if(exists_in_bill == 0)
	{
		printf("\n\aNo Such Product Exists in the Bill\n");
		fclose(pf);
		return;
	}
	
	fseek(fp, 188, SEEK_SET);
	while(fgets(buffer, 250, fp) != NULL)
	{
		line_number++;
		if(line_number == exists_in_bill)
		{
			fseek(fp, start_of_product_quantity, SEEK_CUR);
			fscanf(fp, "%d", &bill_quantity);
			break;
		}
	}
	
	exists_in_products = check_product_name(pf, update_line);
	
	fseek(pf, 188, SEEK_SET);
	line_number = 0;
	while(fgets(buffer, 250, pf) != NULL)
	{
		line_number++;
		if(line_number == exists_in_products)
		{
			fseek(pf, start_of_product_quantity, SEEK_CUR);
			fscanf(pf, "%d", &old_quantity);
			
			product_quantity = old_quantity + bill_quantity;
			
			fgets(buffer, 250, pf);
			fseek(pf, start_of_product_quantity, SEEK_CUR);
			fprintf(pf, "        ");
			fseek(pf, -8, SEEK_CUR);
			printf("%-8d", product_quantity);
			fprintf(pf, "%-8d", product_quantity);
			break;
		}
	}
	printf("\nEnter The New Quantity Of The Product : ");
	while(scanf("%d", &quantity) == 0 || quantity <= 0 || quantity > product_quantity)
	{
		while(getchar() != '\n');
		printf("\aPlease, Enter the New Quantity of The Product between 1 and %d : ", new_quantity);
	}
	
	new_quantity = product_quantity - quantity;
	
	fseek(pf, 188, SEEK_SET);
	line_number = 0;
	while(fgets(buffer, 250, pf) != NULL)
	{
		line_number++;
		if(line_number == exists_in_products)
		{
			fseek(pf, start_of_product_quantity, SEEK_CUR);
			fprintf(pf, "        ");
			fseek(pf, -8, SEEK_CUR);
			fprintf(pf, "%d", new_quantity);
			break;
		}
	}
	
	fseek(fp, 188, SEEK_SET);
	line_number = 0;
	while(fgets(buffer, 250, fp) != NULL)
	{
		line_number++;
		if(line_number == exists_in_bill)
		{
			fseek(fp, start_of_product_quantity, SEEK_CUR);
			fprintf(fp, "        ");
			fseek(fp, -8, SEEK_CUR);
			fprintf(fp, "%d", quantity);
			break;
		}
	}
	
	fclose(pf);
	fclose(fp);
	
	printf("\nThe Product has been Updated Successfully\n");
}
void remove_bill(char filename[])
{
	int len, exists_in_bill, line_number = 0;
	char buffer[250];
	char remove_line[31];
	
	FILE *fp = fopen(filename, "r");
	FILE *fpnew = fopen("Temp.txt", "w");
	
	if(fp == NULL)
	{
		printf("\n\aThe File of Bill does not Exist\n");
		fclose(fpnew);
		remove("Temp.txt");
		return;
	}
	
	printf("\nEnter the ID or Name of the Product You Want To Remove : ");
	fgets(remove_line, 30, stdin);
	len = strlen(remove_line);
	remove_line[len-1] = '\0';
	
	capitalize(remove_line);
	
	exists_in_bill = check_product_name(fp, remove_line);
	if(exists_in_bill == 0)
	{
		printf("\n\aNo such Product Exists\n");
		fclose(fp);
		fclose(fpnew);
		remove("Temp.txt");
		return;
	}
	
	fprintf(fpnew, "============================================================\n");  //60     //8,30,8,3,10 = 59
	fprintf(fpnew, " ID         Product Name            Quantity     Price      \n");
	fprintf(fpnew, "============================================================\n\n");
	
	fseek(fp, 188, SEEK_SET);
	while (fgets(buffer, 250, fp) != NULL)
	{
		line_number++;
		if(line_number != exists_in_bill)
		{
			fprintf(fpnew, "%s", buffer);
		}
	}
	
	fclose(fp);
	fclose(fpnew);
	
	if(remove(filename) == 0 && rename("Temp.txt", filename) == 0)
		printf("\nThe Product has been Deleted Successfully\n");
	else
		perror("\n\aFailed");
}
int generate_bill(char filename[])
{
	int len, line_number, flag = 0;
	char choice;
	double quantity, price, total = 0;
	char buffer[251];
	FILE *fp = fopen(filename, "r");
	if(fp == NULL)
	{
		printf("\n\aThe File does not exist\n");
		return 0;
	}
	fseek(fp, 188, SEEK_CUR);
	if(fgets(buffer, 250, fp) == NULL)
	{
		printf("\n\aThe File does not exist\n");
		return 0;
	}
	system("cls");
	
	rewind(fp);
	while(fgets(buffer, 250, fp) != NULL)
	{
		printf("%s", buffer);
	}
	printf("\n");
	
	printf("Do You Want to Proceed to Checkout(Y) or Make Changes to Bill(N) : ");
	choice = getc(stdin);
	while(choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n')
	{
		fflush(stdin);
		printf("Enter Either 'Y' or 'N' : ");
		choice = getc(stdin);
	}
	if(choice == 'N' || choice == 'n')
	{
		Sleep(50);
		fclose(fp);
		return 0;
	}
	
	fseek(fp, 188, SEEK_SET);
	while(fgets(buffer, 250, fp) != NULL)
	{
		fseek(fp, start_of_product_quantity, SEEK_CUR);
		fscanf(fp, "%lf", &quantity);
		fgets(buffer, 250, fp);
		fseek(fp, start_of_product_price, SEEK_CUR);
		fscanf(fp, "%lf", &price);
		total += quantity * price;
		fgets(buffer, 250, fp);
	}
	fclose(fp);
	
	fp = fopen(filename, "a");
	fprintf(fp, "------------------------------------------------------------\n");
	fprintf(fp, "Total Cost Rs:%.2lf\n", total);
	fclose(fp);
	
	display_products(filename);
	
	fp = fopen("Bills.txt", "a+");
	int i = 1;
	line_number = 0;
	rewind(fp);
	while(fgets(buffer, 250, fp) != NULL)
	{
		line_number++;
	}
	if(line_number != 0)
	{
		rewind(fp);
		while(line_number != i)
		{
			i++;
			flag = 1;
			fgets(buffer, 250, fp);
		}
		fscanf(fp, "%d", &i);
		i++;
	}
	fseek(fp, 0, SEEK_END);
	
	len = strlen(filename);
	*(filename+len-4) = '\0';
	fprintf(fp, "%d. %s\n", i, filename);
	fclose(fp);
	
	return 1;
}
void capitalize(char array[])
{
	int i, flag=1;
	for(i=0; i<30 && array[i] != '\0'; i++)
	{
		if(flag == 1)
		{
			array[i] = toupper(array[i]);
		}
		else
		{
			array[i] = tolower(array[i]);
		}
		if(array[i] == ' ')
		{
			flag = 1;
			continue;
		}
		flag = 0;
	}
}
int check_product_name(FILE *pf, char search_product_name[])
{
	int line_number = 0;
	char line_buffer[250];
	char id_buffer[9];
	char search_buffer[31];
	char source_buffer[31];
	fseek(pf, 188, SEEK_SET);
	
	FILE *temp = fopen("temp.txt", "w+");
	if(isalpha(search_product_name[0]) != 0)
	{
		fprintf(temp, "%-30s", search_product_name);
		rewind(temp);
		fgets(search_buffer, 30, temp);
	}
	else
	{
		fprintf(temp, "%-8s", search_product_name);
		rewind(temp);
		fgets(id_buffer, 8, temp);
	}
	
	while(fgets(line_buffer, 250, pf) != NULL)
	{
		line_number++;
		if(strstr(line_buffer, search_product_name) != NULL)
		{
			if(isalpha(search_product_name[0]) != 0)
			{
				fseek(pf, start_of_product_name, SEEK_CUR);
				fgets(source_buffer, 30, pf);
				fseek(pf, 23, SEEK_CUR);
				
				if(strcmp(source_buffer, search_buffer) == 0)
				{
					fclose(temp);
					remove("temp.txt");
					return line_number;
				}
			}
			else
			{
				fseek(pf, start_of_product_id, SEEK_CUR);
				fgets(source_buffer, 8, pf);
				fseek(pf, 55, SEEK_CUR);
				if(strcmp(source_buffer, id_buffer) == 0)
				{
					fclose(temp);
					remove("temp.txt");
					return line_number;
				}
			}
		}
	}
	
	fclose(temp);
	remove("temp.txt");
				
	return 0;
}
