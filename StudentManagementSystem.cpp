#include<iostream>
#include<fstream>
#include<string>
#include<cstdio>
using namespace std;
class Student
{
	int rollno;
	string name,dept;
	int age;
	public:
		Student(){}
		void input()
		{
			cout<<"Enter roll number ";
			cin>>rollno;
			cout<<"Enter name ";
			cin>>name;
			cout<<"Enter age ";
			cin>>age;
			cout<<"Enter Department ";
			cin>>dept;
		}
		void display()
		{
			cout<<"Roll no : "<<rollno<<endl<<"Name : "<<name<<endl;
			cout<<"Age : "<<age<<endl<<"Department : "<<dept<<endl;
		}
		int getRollNo()
        { return rollno;}
        string getName()
        {
          return name;
        }
        int getAge()
        {
          return age;
        }
        string getDepartment()
        {
          return dept;
        }
};
void addStudent()
{
    Student s;
    s.input();
    ofstream file("students.txt", ios::app);
    file << s.getRollNo() << " "
         << s.getName() << " "
         << s.getAge() << " "
         << s.getDepartment() << endl;
    file.close();
    cout << "Student Added Successfully!";
}
void dispStudent()
{
	ifstream file("students.txt");
	int rollNo;
    string name;
    int age;
    string department;
    while(file >> rollNo >> name >> age >> department)
    {
        cout << "\nRoll No : " << rollNo;
        cout << "\nName : " << name;
        cout << "\nAge : " << age;
        cout << "\nDepartment : " << department;
        cout << "\n------------------";
    }
    file.close();
}
void searchStudent()
{
	int targetRoll;
	cout<<"Enter roll number : ";cin>>targetRoll;
	ifstream file("students.txt");
    int rollNo;
    string name;
    int age;
    string department;
    while(file >> rollNo >> name >> age >> department)
    {  if(rollNo == targetRoll)
        {
            cout << "\nStudent Found\n";
            cout << "Roll No: " << rollNo << endl;
            cout << "Name: " << name << endl;
            cout << "Age: " << age << endl;
            cout << "Department: " << department << endl;
            return;
        }
    }
    cout << "Student Not Found";
}
void updateStudent()
{
	int targetRoll;
    cout << "Enter Roll Number to Update: ";
    cin >> targetRoll;
    ifstream file("students.txt");
    ofstream temp("temp.txt");
    int rollNo, age;
    string name, department;
    bool found = false;
    while(file >> rollNo >> name >> age >> department)
    {
        if(rollNo == targetRoll)
        {
            found = true;
            cout << "\nEnter New Name: ";
            cin >> name;
            cout << "Enter New Age: ";
            cin >> age;
            cout << "Enter New Department: ";
            cin >> department;
            temp << rollNo << " "
                 << name << " "
                 << age << " "
                 << department << endl;
        }
        else
        {
            temp << rollNo << " "
                 << name << " "
                 << age << " "
                 << department << endl;
        }
    }
    file.close();
    temp.close();
    remove("students.txt");
    rename("temp.txt", "students.txt");
    if(found)
        cout << "\nStudent Updated Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}
void deleteStudent()
{
	int targetRoll;
	cout<<"Enter roll number to delete : ";cin>>targetRoll;
	ifstream file("students.txt");
    ofstream temp("temp.txt");
    int rollNo, age;
    string name, department;
    bool found = false;
    while(file >> rollNo >> name >> age >> department)
    {
        if(rollNo == targetRoll)
        {
            found = true;
            continue;      // Skip this student
        }
        temp << rollNo << " "
             << name << " "
             << age << " "
             << department << endl;
    }
    file.close();
    temp.close();
    remove("students.txt");
    rename("temp.txt", "students.txt");
    if(found)
        cout << "\nStudent Deleted Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}
int main()
{
	int choice;
	do
	{
		cout<<"\n---------MENU----------"<<endl;
		cout<<"1. Add Student\n2. Display Students\n3. Search Student\n4. Update Student\n5. Delete Student\n6. Exit";
	    cout<<"\nEnter choice : ";cin>>choice;
	    switch(choice)
	    {
	        case 1:
		   	    addStudent();
		   	    break;
		   	case 2:
		   		dispStudent();
		   		break;
		   	case 3:
		   		searchStudent();
		   		break;
		   	case 4:
		   		updateStudent();
		   		break;
		   	case 5:
		   		deleteStudent();
		   		break;
		   	case 6:
		   		cout<<"Exit Successfully\n";
		   		break;
		    default:
			    cout<<"Invalid input\n";   	
		   		break;
		}
	}while(choice!=6);
	return 0;
}
