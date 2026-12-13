
#!/bin/bash

while true
do
echo "1. Create Address Book"
echo "2. View Address Book"
echo "3. Modify Record"
echo "4. Exit"

read -p "Enter choice: " ch

if [ "$ch" = "1" ]
then
    > addressbook.txt
    echo "Address Book Created"

elif [ "$ch" = "2" ]
then
    echo "ID | NAME | PHONE"
    column -t -s '|' addressbook.txt

elif [ "$ch" = "3" ]
then
    read -p "Enter ID to modify: " id

    if grep -q "^$id|" addressbook.txt
    then
        read -p "Enter New Name: " name
        read -p "Enter New Phone: " phone

        sed -i "s/^$id|.*/$id|$name|$phone/" addressbook.txt
        echo "Record Modified"
    else
        echo "Record Not Found"
    fi

elif [ "$ch" = "4" ]
then
    exit

else
    echo "Invalid Choice"
fi

done

#sed -i 's/\r$//' Chit03_AddressBook_View_Modify.sh

# 1. Use the following commands to check the files and compiler:
#    ls
#    gcc --version
#
# 6. If GCC is not installed, execute:
#    sudo apt update
#    sudo apt install build-essential

# Practical 3 - Shell Programming (Address Book)
# Steps to Execute:
# chmod +x Chit03_AddressBook_View_Modify.sh
# ./Chit03_AddressBook_View_Modify.sh
#
# 1. Select option 1 to create the address book.
# 2. Exit the program.
# 3. Add a sample record manually using:
#    echo "101|Asha|9876543210" >> addressbook.txt
# 4. Run the program again.
# 5. Select option 2 to view all records.
# 6. Select option 3 to modify an existing record.
# 7. Enter the ID and updated Name and Phone Number.
# 8. Select option 2 to verify the modified record.
# 9. Select option 4 to exit.
# If the column command is not found, execute:
# sudo apt install bsdextrautils