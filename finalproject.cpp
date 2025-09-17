#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <conio.h>
using namespace std;
int productcode;
int productprice;
int productstock;
string productname;
int code, price, stock, option;
string name;
fstream inventory;
fstream receipt;
fstream temp;



void addproduct();
void editproduct();
void deleteproduct();
void deleteinventory();
void searchproduct(bool);
void buyer();
void checkout();
void display(bool);

int main()
{
	string email, password;
	int attempt = 0;
start:
	system("cls");
	cout << "Welcome to the Inventory Management System!" << endl;
	cout << "\n------------------MAIN MENU--------------------" << endl;
	cout << "===============================================" << endl;
	cout << "|          1 ==>  ADMINISTRATOR               |" << endl;
	cout << "|          2 ==>  BUYER                       |" << endl;
	cout << "|          3 ==>  EXIT                        |" << endl;
	cout << "===============================================" << endl;
	cout << "|          PLEASE ENTER YOUR CHOICE           |" << endl;
	cout << "===============================================" << endl;
	cin >> option;
	system("cls");
	switch (option)
	{
	case 1:
	identity:
		password.clear();
		cout << "Prove your Identity" << endl;
		cout << "===================" << endl;
		cout << "Email : ";
		cin >> email;
		cout << "Password : ";
		char ch;
		while ((ch = _getch()) != 13)
		{
			password.push_back(ch);
			cout << "*";
		}

		// if (email == "inventory.management@umt.com" && password == "inventory123")
		if (email == "inventory@umt.com" && password == "admin123")
		{
			system("cls");
		admin:
			system("cls");
			cout << "\n--------------ADMINISTRATION MENU------------" << endl
				 << endl;
			cout << "=============================================" << endl;
			cout << "|          1 ==>  ADD PRODUCT               |" << endl;
			cout << "|          2 ==>  SEARCH PRODUCT            |" << endl;
			cout << "|          3 ==>  DISPLAY PRODUCTS          |" << endl;
			cout << "|          4 ==>  EDIT PRODUCT              |" << endl;
			cout << "|          5 ==>  DELETE PRODUCT            |" << endl;
			cout << "|          6 ==>  DELETE INVENTORY          |" << endl;
			cout << "|          7 ==>  BACK TO MAIN MENU         |" << endl;
			cout << "=============================================" << endl;
			cout << "|          PLEASE ENTER YOUR CHOICE         |" << endl;
			cout << "=============================================" << endl;
			cin >> option;
			system("cls");

			switch (option)
			{
			case 1:
				addproduct();
				goto admin;

			case 2:
				searchproduct(false);
				goto admin;
			case 3:
				display(false);
				goto admin;
			case 4:
				editproduct();
				goto admin;
			case 5:
				deleteproduct();
				goto admin;
			case 6:
				deleteinventory();
				goto admin;

			case 7:
				goto start;

			default:
				cout << "Invalid Input" << endl;
				goto admin;
			}
		}
		else
		{
			attempt++;
		}
		if (attempt < 3)
		{
			cout << "Invalid Email or Password" << endl;
			goto identity;
		}
		else
		{
			cout << "TOO MANY WRONG ATTEMPTS!";
			break;
		}
	case 2:
		buyer();
		goto start;
	case 3:
		return 0;
	}
	return 0;
}

void addproduct()
{

start:
	system("cls");

	bool found = false;
	srand(time(0));
	code = rand() % 999 + 100;

	inventory.open("inventory.txt", ios::in);
	if (!inventory)
	{
		inventory.open("inventory.txt", ios::out | ios::app);
		cout << "Enter the product name : ";
		cin >> name;
		cout << "Enter the product price : ";
		cin >> price;
		cout << "Enter the product quantity : ";
		cin >> stock;
		inventory << code << "\t\t" << name << "\t\t" << price << "\t\t" << stock << "\n";
		inventory.close();
	}

	else
	{
	
		cout << "Enter the product name : ";
		cin >> name;
		while (inventory >> productcode >> productname >> productprice >> productstock)
		{
			if (name == productname)
			{
				cout << "This product already exist in the inventory" << endl;
				found = true;
			}
		}
		inventory.close();
		if (found == false)
		{
			inventory.open("inventory.txt", ios::out | ios::app);

		price:
			cout << "Enter the product price : ";
			cin >> price;
			if (price < 0)
			{
				cout << "Price can not be less than zero" << endl;
				goto price;
			}

		stock:
			cout << "Enter the product quantity : ";
			cin >> stock;
			if (stock < 0)
			{
				cout << "Value of stock can not be less than zero" << endl;
				goto stock;
			}
			inventory << code << "\t\t" << name << "\t\t" << price << "\t\t" << stock << "\n";
			inventory.close();
		}
	}

option:


	cout << "Press 1 to add another product\nPress 0 to exit : ";
	cin >> option;
	system("cls");

	switch (option)
	{
	case 1:
		goto start;
		break;

	case 0:
		break;

	default:
		cout << "invalid input" << endl;
		goto option;
	}
}

void searchproduct(bool buy)
{
search:
	system("cls");

	bool found = false;
	cout << "Which product do you want to search?" << endl;
	cout << "NAME : ";
	cin >> name;
	inventory.open("inventory.txt", ios::in);
	if (!inventory)
	{
		cout << "Product not found" << endl;
	}
	else
	{
		
		while (inventory >> productcode >> productname >> productprice >> productstock)
		{
			if (name == productname)
			{
				cout << "=====================================================" << endl;
				(buy) ? cout << "CODE\t\tNAME\t\tPRICE\t\t" << endl
					  : cout << "CODE\t\tNAME\t\tPRICE\t\tSTOCK" << endl;
				cout << "=====================================================" << endl;
				if (buy)
				{
					cout << "|" << productcode << "\t\t"
						 << "|" << productname << "\t\t"
						 << "|" << productprice << endl;
				}
				else
				{
					cout << "|" << productcode << "\t\t"
						 << "|" << productname << "\t\t"
						 << "|" << productprice << "\t\t"
						 << "|" << productstock << endl;
				}
				cout << "=====================================================" << endl;
				found = true;
			}
		}
		if (!found)
		{
			cout << "Product not found" << endl;
		}
	}
	inventory.close();

option:
	cout << "Press 1 to search another product\nPress 0 to exit : ";
	cin >> option;
	system("cls");

	switch (option)
	{
	case 1:
		goto search;

	case 0:
		break;

	default:
		cout << "invalid input" << endl;
		goto option;
	}
}
void display(bool buy)
{
	system("cls");

	inventory.open("inventory.txt", ios::in);
	if (!inventory)
	{
		cout << "Inventory not found" << endl;
	}
	else
	{
		cout << "=====================================================" << endl;
		(buy) ? cout << "CODE\t\tNAME\t\tPRICE\t\t" << endl
			  : cout << "CODE\t\tNAME\t\tPRICE\t\tSTOCK" << endl;
		cout << "=====================================================" << endl;
		while (inventory >> productcode >> productname >> productprice >> productstock)
		{
			if (buy)
			{
				cout << "|" << productcode << "\t\t"
					 << "|" << productname << "\t\t"
					 << "|" << productprice << endl;
			}
			else
				cout << "|" << productcode << "\t\t"
					 << "|" << productname << "\t\t"
					 << "|" << productprice << "\t\t"
					 << "|" << productstock << endl;
		}
		cout << "=====================================================" << endl;
		inventory.close();
	}
	system("pause");
}

void editproduct()
{
start:
	system("cls");

	bool found = false;
	bool token = false;
	string readname;
	int readcode;
	streampos position;
	display(false);
	inventory.open("inventory.txt", ios::in);
	if (!inventory)
	{
		cout << "Inventory not Found" << endl;
		return;
	}
	else
	{
		temp.open("temp.txt", ios::out | ios::app);
		cout << "\nEnter the code of the product you want to Edit :";
		cin >> code;

		while (inventory >> productcode >> productname >> productprice >> productstock)
		{
			
			
			if (productcode == code)
			{
				system("cls");
				position = inventory.tellg();
				found = true;
				token = true;
				cout << "\nCODE\t\tNAME\t\tPRICE\t\tSTOCK" << endl;
				cout << "=====================================================" << endl;
				cout << productcode << "\t\t" << productname << "\t\t" << productprice << "\t\t" << productstock << endl;
			edit:
				cout << "What do you want to Edit" << endl;
				cout << "1.Name\n2.Price\n3.Stock\n4.Go back" << endl;
				cout << "Choose your Option :";
				cin >> option;
				switch (option)
				{
				case 1:
					cout << "Enter the new name of the product :";
					cin >> name;
					system("cls");
					productname = name;
					// inventory.clear();
					// inventory.seekg(0, ios::beg);
					// while (inventory >> readcode >> readname >> price >> stock)
					// {
					// 	if (name == readname)
					// 	{
					// 		cout << "This product already exist in the inventory" << endl;
					// 		temp.close();
					// 		inventory.close();
					// 		remove("temp.txt");
					// 		goto option;
					// 	}
					// }

					temp << productcode << "\t\t" << productname << "\t\t" << productprice << "\t\t" << productstock << endl;
					cout << "Product Edited\nNew details are :" << endl;
					cout << "CODE\t\tNAME\t\tPRICE\t\tSTOCK" << endl;
					cout << "=====================================================" << endl;
					cout << productcode << "\t\t" << productname << "\t\t" << productprice << "\t\t" << productstock << endl;

					break;

				case 2:
				price:
					cout << "Enter the new Price of the product :";
					cin >> productprice;
					if (productprice < 0)
					{
						cout << "Price can not be less than zero" << endl;
						goto price;
					}
					system("cls");
					temp << productcode << "\t\t" << productname << "\t\t" << productprice << "\t\t" << productstock << endl;
					cout << "Product Edited\nNew details are :" << endl;
					cout << "CODE\t\tNAME\t\tPRICE\t\tSTOCK" << endl;
					cout << "=====================================================" << endl;
					cout << productcode << "\t\t" << productname << "\t\t" << productprice << "\t\t" << productstock << endl;
					break;

				case 3:
				stock:
					cout << "Enter the new Stock of the product :";
					cin >> stock;
					if (stock < 0)
					{
						cout << "Value of stock can not be less than zero" << endl;
						goto stock;
					}
					system("cls");
					productstock += stock;
					temp << productcode << "\t\t" << productname << "\t\t" << productprice << "\t\t" << productstock << endl;
					cout << "Product Edited\nNew details are :" << endl;
					cout << "CODE\t\tNAME\t\tPRICE\t\tSTOCK" << endl;
					cout << "=====================================================" << endl;
					cout << productcode << "\t\t" << productname << "\t\t" << productprice << "\t\t" << productstock << endl;
					break;

				case 4:
				temp << productcode << "\t\t" << productname << "\t\t" << productprice << "\t\t" << productstock << endl;
					break;

				default:
					cout << "Invalid Input" << endl;
					goto edit;
				}
			}
			else
			{
				temp << productcode << "\t\t" << productname << "\t\t" << productprice << "\t\t" << productstock << endl;
			}
			// if (token)
			// {
			// 	inventory.clear();
			// 	inventory.seekg(-3 + position);
			// 	token = false;
			// }
		}
	}
	if (!found)
	{
		cout << "Product not found" << endl;
	}
	inventory.close();
	temp.close();
	remove("inventory.txt");
	rename("temp.txt", "inventory.txt");

option:
	cout << "Prees 1 to edit another product\nPress 0 to go back" << endl;
	cout << "Choose your option : ";
	cin >> option;

	switch (option)
	{
	case 1:
		goto start;

	case 0:
		system("cls");
		break;

	default:
		goto option;
	}
}

void deleteproduct()
{

start:
	system("cls");

	bool found = false;
	display(false);
	inventory.open("inventory.txt", ios::in);
	if (!inventory)
	{
		cout << "Inventory not Found" << endl;
		return;
	}
	else
	{
		temp.open("temp.txt", ios::out | ios::app);
		cout << "\nEnter the code of the product you want to delete :";
		cin >> code;
		while (inventory >> productcode >> productname >> productprice >> productstock)
		{
			if (code == productcode)
			{
				cout << "Product deleted" << endl;
				found = true;
			}
			else
			{
				temp << productcode << "\t" << productname << "\t" << productprice << '\t' << productstock << endl;
			}
		}
	}

	if (found == false)
	{
		cout << "Product not found" << endl;
	}
	inventory.close();
	temp.close();
	remove("inventory.txt");
	rename("temp.txt", "inventory.txt");

option:
	cout << "Press 1 to Delete another product\nPress 0 to go back" << endl;
	cout << "Choose your option : ";
	cin >> option;
	system("cls");

	switch (option)
	{
	case 1:
		goto start;

	case 0:
		system("cls");
		break;

	default:
		goto option;
	}
}

void deleteinventory()
{
	system("cls");
option:
	cout << "Are you sure you want to delete inventory?" << endl;
	cout << "1.YES\n2.NO" << endl;
	cin >> option;
	switch (option)
	{
	case 1:
		remove("inventory.txt");
		cout << "Inventory Deleted" << endl;
		break;
	case 2:
		return;
	default:
		cout << "Invalid input";
		goto option;
	}
}

void buyer()
{
buyer:
	cout << "\n-------------------Buyer Menu-----------------" << endl;
	cout << endl;
	cout << "===============================================" << endl;
	cout << "|            1 ==>  BUY PRODUCT               |" << endl;
	cout << "|            2 ==>  SEARCH PRODUCT            |" << endl;
	cout << "|            3 ==>  MAIN MENU                 |" << endl;
	cout << "===============================================" << endl;
	cout << "|            Please enter your choice         |" << endl;
	cout << "===============================================" << endl;
	cin >> option;
	if (option == 1)
	{
	start:
		int total, quantity;
		bool found = false;
		display(true);
		inventory.open("inventory.txt", ios::in);

		if (!inventory)
		{
			cout << "Inventory not found" << endl;
			return;
		}
		receipt.open("receipt.txt", ios::out | ios::app);
		cout << "Enter the Product Code of the item you want to purchase : ";
		cin >> code;
		system("cls");
		while (inventory >> productcode >> productname >> productprice >> productstock)
		{
			if (productcode == code)
			{

				found = true;
				cout << "\nProduct Name : " << productname << endl;
				cout << "Price per Item : Rs " << productprice << endl;

				cout << "Enter the quantity you wish to buy : ";
				cin >> quantity;
				if (quantity > productstock)
				{
					cout << "Sorry! we don't have that much" << endl;
					quantity = 0;
				}
				else if (quantity < 0)
				{
					cout << "Quantity can not be less than zero" << endl;
					quantity = 0;
				}
				else if (quantity <= productstock)
				{
					cout << "Product added in cart" << endl;
					total = quantity * productprice;
					receipt << productcode << "\t" << productname << "\t" << productprice << "\t" << quantity << "\t" << total << endl;
				}
			}
		}
		if (!found)
		{
			cout << "Please enter correct product code" << endl;
		}
		inventory.close();
		receipt.close();

		inventory.open("inventory.txt", ios::in);
		temp.open("temp.txt", ios::out | ios::app);
		while (inventory >> productcode >> productname >> productprice >> productstock)
		{
			if (productcode == code)
			{
				productstock -= quantity;
				temp << productcode << "\t\t" << productname << "\t\t" << productprice << "\t\t" << productstock << endl;
			}

			else
			{
				temp << productcode << "\t\t" << productname << "\t\t" << productprice << "\t\t" << productstock << endl;
			}
		}
		inventory.close();
		temp.close();
		remove("inventory.txt");
		rename("temp.txt", "inventory.txt");

	option:
		cout << "1. Continue shopping" << endl;
		cout << "2. Check Out" << endl;
		cout << "Choose your option :";
		cin >> option;
		switch (option)
		{
		case 1:
			goto start;

		case 2:
			checkout();
			break;

		default:
			cout << "Invalid Input" << endl;
			goto option;
		}
	}
	else if (option == 2)
	{
		searchproduct(true);
		goto buyer;
	}
	else
		return;
}

void checkout()
{
	int quantity, total, amount = 0;
	receipt.open("receipt.txt", ios::in);
	if (!receipt)
	{
		cout << "File not found" << endl;
	}
	else
	{
		cout << "CODE\t\t NAME\t\tPRICE\t\tQUANTITY\t\tTOTAL" << endl;
		cout << "=============================================================================" << endl;
		while (receipt >> productcode >> productname >> productprice >> quantity >> total)
		{
			cout << productcode << "\t\t" << productname << "\t\t" << productprice << "\t\t" << quantity << "\t\t\t" << total << endl;
			amount += total;
		}
		cout << "=============================================================================" << endl;
		cout << "\t\t\t\t\t\t\t|Total Amount = Rs " << amount << "|" << endl;
	}
	receipt.close();
	remove("receipt.txt");
	exit(0);
}
