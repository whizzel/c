#!/bin/bash

while true
do
    echo "1. Create"
    echo "2. Insert"
    echo "3. Delete"
    echo "4. Exit"

    read -p "Enter choice: " ch

    if [ "$ch" = "1" ]; then
        touch addressbook.txt
        echo "Address Book Created"

    elif [ "$ch" = "2" ]; then
        if [ ! -f addressbook.txt ]; then
            echo "Please create the address book first."
            continue
        fi
        read -p "Enter ID: " id

        if grep -q "^$id|" addressbook.txt; then
            echo "Duplicate ID"
        else
            read -p "Enter Name: " name
            read -p "Enter Phone: " phone
            echo "$id|$name|$phone" >> addressbook.txt
            echo "Record Inserted"
        fi

    elif [ "$ch" = "3" ]; then
        if [ ! -f addressbook.txt ]; then
            echo "Please create the address book first."
            continue
        fi
        read -p "Enter ID: " id
        grep -v "^$id|" addressbook.txt > temp.txt
        mv temp.txt addressbook.txt
        echo "Record Deleted"

    elif [ "$ch" = "4" ]; then
        exit 0
    else
        echo "Invalid Choice"
    fi
done

# If a Windows line-ending error occurs, run:
# sed -i 's/\r$//' Chit01_AddressBook_Insert_Delete.sh

# Practical 1 - Shell Programming (Address Book)
# Steps to Execute:
# chmod +x Chit01_AddressBook_Insert_Delete.sh
# ./Chit01_AddressBook_Insert_Delete.sh
# 1. Select option 1 to create the address book.
# 2. Select option 2 to insert a record; enter ID, Name and Phone Number.
# 3. Select option 2 again to insert another record.
# 4. Enter an existing ID to test duplicate ID validation.
# 5. Select option 3 to delete a record by entering its ID.
# 6. Select option 4 to exit.
# Note: Create the address book before inserting or deleting records.
