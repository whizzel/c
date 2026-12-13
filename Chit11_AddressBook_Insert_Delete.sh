
#!/bin/bash

while true
do
    echo "1. Create Address Book"
    echo "2. Insert Record"
    echo "3. Delete Record"
    echo "4. Exit"

    read -p "Enter choice: " ch

    if [ "$ch" = "1" ]
    then
        touch addressbook.txt
        echo "Address Book Created"

    elif [ "$ch" = "2" ]
    then
        read -p "Enter ID: " id

        if grep -q "^$id|" addressbook.txt
        then
            echo "Duplicate ID"
        else
            read -p "Enter Name: " name
            read -p "Enter Phone: " phone

            echo "$id|$name|$phone" >> addressbook.txt
            echo "Record Inserted"
        fi

    elif [ "$ch" = "3" ]
    then
        read -p "Enter ID to delete: " id

        grep -v "^$id|" addressbook.txt > temp.txt
        mv temp.txt addressbook.txt

        echo "Record Deleted"

    elif [ "$ch" = "4" ]
    then
        exit

    else
        echo "Invalid Choice"
    fi

done

#sed -i 's/\r$//' Chit11_AddressBook_Insert_Delete.sh

# 1. Use the following commands to check the files and compiler:
#    ls
#    gcc --version
#
# 6. If GCC is not installed, execute:
#    sudo apt update
#    sudo apt install build-essential

# Practical 11 - Shell Programming (Address Book)
# Steps to Execute:
# chmod +x Chit11_AddressBook_Insert_Delete.sh
# ./Chit11_AddressBook_Insert_Delete.sh
#
# 1. Select option 1 to create the address book.
# 2. Select option 2 to insert a record.
# 3. Enter ID, Name and Phone Number.
# 4. Select option 2 again to insert additional records.
# 5. Select option 3 to delete a record by entering its ID.
# 6. Select option 4 to exit.
#
# Note: Select option 1 to create the address book before inserting or deleting records.