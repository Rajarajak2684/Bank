//.......HOSPITAL MANAGEMENT SYSTEM.........
#include<iostream.h>
#include<conio.h>
#include<stdio.h>
#include<process.h>
#include<fstream.h>
#include<string.h>
class Bank
{
 protected:
 char pat_nm[50],dr_nm[50],age[5],gender[10],disease[50],assign[30],item_name[20],special[50],day[50],date[50],time[50];
 int menuchoice,choice,found,pat,dr,i,j,k,count,counter,dlt_count,pat_id,dr_id,appoint_id,search,edit,dlt,dupli,temp_id;
 double room,med,food,n_day,gst,total,t_bill,amt,code,rt,qty;
 public:
 Bank();
 void menu();
 //patient
 void patientMenu();
 void addPatient();
 void searchPatient();
 void updatePatient();
 void deletepatient();
 void viewPatient();
 //doctor
 void doctorMenu();
 void addDoctor();
 void updateDoctor();
 void searchDoctor();
 void deleteDoctor();
 void viewDoctor();
 //appointment
 void appointmentMenu();
 void addAppointment();
 void viewAppointment();
 void searchAppointment();
 void updateAppointment();
 void deleteAppointment();
//generate bill
void billingMenu();
void generateBill();
void viewBill();
//inventory
void inventoryMenu();
void addInventory();
void searchInventory();
void updateInventory();
void deleteInventory();
void viewInventory();
};
void Bank :: Bank()
{
  gotoxy(20,2);
  cout<<".......HOSPTIAL MANAGEMENT SYSTEM.......";
  cout<<"\n=========================================================================";
}
 void Bank :: menu(void)
{
 k=1;
 while(k!=0)
 {
 cout<<"\n=========================MAIN MODULE=====================================";
 cout<<"\n\t\t\t1. Patient module:";
 cout<<"\n\t\t\t2. Doctor module:";
 cout<<"\n\t\t\t3. Appointment module:";
 cout<<"\n\t\t\t4. Billing module:";
 cout<<"\n\t\t\t5. Medical Inventory:";
 cout<<"\n\t\t\t6. Exit:";
 cout<<"\n\t\t\t Enter Choice:";
 cin>>menuchoice;
 clrscr();
 switch(menuchoice)
 {
	case 1:
			patientMenu();
	break;

	case 2:
			doctorMenu();
	break;

	case 3:
			appointmentMenu();
	break;

	case 4:
			billingMenu();
	break;

	case 5:
			inventoryMenu();
	break;

	case 6:
			exit(0);
	break;

	default:
			cout<<"Invalid choice";
	break;
     }
	 k--;
	 if(k==0)
	  k++;
	 }
      }

  void Bank :: patientMenu(void)
  {
	j=1;
	while(j!=0)
	{
	cout<<"\n=========================PATIENT MODULE======================================";
	cout<<"\n\t\t\t1. Registration New Patient:";
	cout<<"\n\t\t\t2. Search Patient:";
	cout<<"\n\t\t\t3. Edit & update Patient:";
	cout<<"\n\t\t\t4. Delete Patient:";
	cout<<"\n\t\t\t5. Patient List:";
	cout<<"\n\t\t\t6. Back:";
	cout<<"\n\t\t\t7. Exit:";
	cout<<"\n\t\t\t Enter Choice:";
	cin>>choice;
	clrscr();
	 switch(choice)
	{
		case 1:
				addPatient();
		break;

		case 2:
				searchPatient();
		break;

		case 3:
				updatePatient();
		break;

		case 4:
				deletepatient();
		break;

		case 5:
				viewPatient();
		break;

		case 6:
				Bank ob;
				ob.menu();
		 break;

		case 7:
			exit(0);
		 break;

		 default:
				cout<<"Invalid choice";
		break;
		}
	j--;
	if(j==0)
	{
	 j++;
	}
    }
 }

//=============================ADD PATIENT================================================
	 void Bank :: addPatient(void)
	 {
		gotoxy(60,23);
		cout<<"Press 0 to exit";
		count=0;
		counter=0;
		ifstream inf1("count.txt");
		inf1>>count;
		inf1.close();


		ofstream outf1("Patient_Form.txt",ios::app);
		ofstream outf2("count.txt");

		gotoxy(1,1);
		pat_id=-1;
		cout<<"Patient_id";
		gotoxy(15,1);
		cout<<"Name";
		gotoxy(35,1);
		cout<<"Age";
		gotoxy(42,1);
		cout<<"Gender";
		gotoxy(52,1);
		cout<<"Disease";
		gotoxy(65,1);
		cout<<"Doctor assigned";

		while(pat_id!=0)
		{
		gotoxy(5,counter+2);
		cin>>pat_id;

		if(pat_id==0)
		break;

		//duplicate id check
		dupli=0;
		ifstream inf2("Patient_Form.txt");
		while(inf2>>temp_id)
		{
		  inf2>>pat_nm>>age>>gender>>disease>>assign;
		 if(temp_id==pat_id)
		 {
		  dupli=1;
		  break;
		 }
		}
		inf2.close();

		if(dupli==1)
		{
		 cout<<"\nPatient id already exist";
		 getch();
		 break;
		}

		outf1<<pat_id<<"\t";

		gotoxy(13,counter+2);
		cin>>pat_nm;
		outf1<<pat_nm<<"\t";

		gotoxy(35,counter+2);
		cin>>age;
		outf1<<age<<"\t";

		gotoxy(42,counter+2);
		cin>>gender;
		outf1<<gender<<"\t";

		gotoxy(52,counter+2);
		cin>>disease;
		outf1<<disease<<"\t";

		//doctor assign to patient
		found=0;
		ifstream inf25("Doctor.txt");
		while(inf25>>dr_id>>dr_nm>>special>>day>>time)
		{
		if(strcmpi(disease,special)==0)
		{
		found++;
		gotoxy(65,counter+2);
		cout<<dr_nm;
		outf1<<dr_nm<<"\n";
		 break;
		}
		}
		inf25.close();
		if(found==0)
		{
		  gotoxy(65,counter+2);
		 cout<<"Doctor not found";
		}

		counter++;
		count++;
		 }
		outf2<<count;
		outf1.close();
		outf2.close();
		clrscr();
	}

//=============================SearchPatient==================================
	 void Bank :: searchPatient(void)
	 {
		counter=0;
		ifstream inf3("Patient_Form.txt");
		ifstream inf4("count.txt");
		inf4>>count;

		cout<<"\nSearch the patient by id:";
		cin>>search;

		for(i=0;i<count;i++)
		{
			inf3>>pat_id;
			inf3>>pat_nm;
			inf3>>age;
			inf3>>gender;
			inf3>>disease;
			inf3>>dr_nm;

			if(search==pat_id)
			{
			 counter++;
			cout<<"\nPatient id="<<pat_id;
			 cout<<"\nPatient name="<<pat_nm;
			 cout<<"\nAge="<<age;
			 cout<<"\nGender="<<gender;
			 cout<<"\nDisease="<<disease;
			 cout<<"\nDoctor assigned="<<dr_nm<<"\n";
			}
	    }
	       if(counter==0)
	       {
				cout<<"\nPatient not found";
	       }
			inf3.close();
			inf4.close();

	}

//===========================updatePatient====================================
	 void Bank :: updatePatient(void)
	 {
		ifstream inf5("Patient_Form.txt");
		ifstream inf6("count.txt");
		ofstream outf3("Temporary.txt");
		inf6>>count;
		counter=0;
		cout<<"\nEnter the patient id that you have to edit:";
		cin>>edit;
		for(i=1;i<=count;i++)
		{
		inf5>>pat_id;
		inf5>>pat_nm;
		inf5>>age;
		inf5>>gender;
		inf5>>disease;
		inf5>>dr_nm;
		if(edit==pat_id)
		{
		 counter++;
		 cout<<"\nPatient id="<<pat_id;
		 cout<<"\nPatient name="<<pat_nm;
		 cout<<"\nAge="<<age;
		 cout<<"\nGender="<<gender;
		 cout<<"\nDisease="<<disease;
		 cout<<"\nDoctor assign="<<dr_nm;

		cout<<"\n\n patient id:";
		cout<<pat_id<<endl;
		cout<<"Enter Patient name:";
		cin>>pat_nm;
		cout<<"Enter age:";
		cin>>age;
		cout<<"Enter gender:";
		cin>>gender;
		cout<<"Enter disease:";
		cin>>disease;
		cout<<"doctor assign:";

		found=0;
		ifstream inf25("Doctor.txt");
		while(inf25>>dr_id>>dr_nm>>special>>day>>time)
		{
		if(strcmpi(special,disease)==0)
		{
		found++;
		cout<<dr_nm;
		break;
		}
		}
		inf25.close();
		if(found==0)
		{
		 cout<<"Doctor not found";
		}

		}
		outf3<<pat_id<<"\t";
		outf3<<pat_nm<<"\t";
		outf3<<age<<"\t";
		outf3<<gender<<"\t";
		outf3<<disease<<"\t";
		outf3<<dr_nm<<"\n";
		}
		if(counter==0)
		{
		 cout<<"\nWrong Patient id";
		}
		inf5.close();
		inf6.close();
		outf3.close();

		ifstream inf7("Temporary.txt");
		ifstream inf8("count.txt");
		ofstream outf4("Patient_Form.txt");
		inf8>>count;
		for(i=1;i<=count;i++)
		{
		 inf7>>pat_id;
		 inf7>>pat_nm;
		 inf7>>age;
		 inf7>>gender;
		 inf7>>disease;
		 inf7>>dr_nm;

		 outf4<<pat_id<<"\t"<<pat_nm<<"\t"<<age<<"\t"<<gender<<"\t"<<disease<<"\t"<<dr_nm<<"\n";
		}
		inf7.close();
		inf8.close();
		outf4.close();
	 }

//================================deletePatient===============================
	 void Bank :: deletepatient(void)
	 {
		ifstream inf9("Patient_Form.txt");
		ifstream inf10("count.txt");
		ofstream outf5("Temp.txt");
		inf10>>count;
		dlt_count=0;
		cout<<"Enter the id you want to delete:";
		cin>>dlt;

		for(i=1;i<=count;i++)
		{
		 inf9>>pat_id;
		 inf9>>pat_nm;
		 inf9>>age;
		 inf9>>gender;
		 inf9>>disease;
		 inf9>>dr_nm;

		 if(pat_id!=dlt)
		 {
		  dlt_count++;
		  outf5<<pat_id<<"\t";
		  outf5<<pat_nm<<"\t";
		  outf5<<age<<"\t";
		  outf5<<gender<<"\t";
		  outf5<<disease<<"\t";
		  outf5<<dr_nm<<"\n";
		 }
		}

		inf9.close();
		inf10.close();
		outf5.close();
		if(dlt_count==count)
		{
		 cout<<"Patient id not found";
		}
		else
		{
		 cout<<"Deleted successfully";
		}

		ofstream outf6("Patient_Form.txt");
		ifstream inf11("count.txt");
		inf11>>count;
		ifstream inf12("Temp.txt");
		dlt_count;
		for(i=1;i<=dlt_count;i++)
		{
		  inf12>>pat_id;
		  inf12>>pat_nm;
		  inf12>>age;
		  inf12>>gender;
		  inf12>>disease;
		  inf12>>dr_nm;

		  outf6<<pat_id<<"\t";
		  outf6<<pat_nm<<"\t";
		  outf6<<age<<"\t";
		  outf6<<gender<<"\t";
		  outf6<<disease<<"\t";
		  outf6<<dr_nm<<"\n";
		}
		inf11.close();
		outf6.close();
		inf12.close();

		ofstream outf7("count.txt");
		outf7<<dlt_count;
		outf7.close();
	}

//============================viewPatient=====================================
	 void Bank :: viewPatient(void)
	 {
		ifstream inf13("Patient_Form.txt");
		ifstream inf14("count.txt");
		inf14>>count;
		counter=0;
		cout<<"===============================================================================\n";
		cout<<"Patient_id";
		gotoxy(15,2);
		cout<<"Name";
		gotoxy(35,2);
		cout<<"Age";
		gotoxy(42,2);
		cout<<"Gender";
		gotoxy(52,2);
		cout<<"Disease";
		gotoxy(65,2);
		cout<<"Doctor assigned";
		cout<<"\n===============================================================================\n";
		for(i=1;i<=count;i++)
		{
		inf13>>pat_id;
		inf13>>pat_nm;
		inf13>>age;
		inf13>>gender;
		inf13>>disease;
		inf13>>dr_nm;
		cout<<pat_id;
		gotoxy(15,counter+4);
		cout<<pat_nm;
		gotoxy(35,counter+4);
		cout<<age;
		gotoxy(42,counter+4);
		cout<<gender;
		gotoxy(52,counter+4);
		cout<<disease;
		gotoxy(65,counter+4);
		cout<<dr_nm<<endl;
		counter++;
		}
		cout<<"===============================================================================";
		getch();
		clrscr();
		inf13.close();
		inf14.close();
	}


//==============================DoctorMenu====================================
  void Bank :: doctorMenu(void)
  {
	j=1;
	while(j!=0)
       {
	cout<<"\n=========================DOCTOR MODULE=====================================";
	cout<<"\n\t\t\t1. Add New Doctor:";
	cout<<"\n\t\t\t2. Edit & update Doctor:";
	cout<<"\n\t\t\t3. Search Doctor:";
	cout<<"\n\t\t\t4. Delete Doctor:";
	cout<<"\n\t\t\t5. Doctor List:";
	cout<<"\n\t\t\t6. Back:";
	cout<<"\n\t\t\t7. Exit:";
	cout<<"\n\t\t\t   Enter Choice:";
	cin>>choice;
	clrscr();
	switch(choice)
	{
		case 1:
				addDoctor();
		break;

		case 2:
				updateDoctor();
		break;

		case 3:
				searchDoctor();
		break;

		case 4:
				deleteDoctor();
		break;

		case 5:
				viewDoctor();
		break;

		case 6:
				Bank ob;
				ob.menu();
		break;

		case 7:
				exit(0);
		break;

		default:
				cout<<"Invalid choice";
		break;
		}
	j--;
	if(j==0)
	{
	 j++;
	}
       }
	}

//===========================addDoctor========================================
	 void Bank :: addDoctor(void)
	 {
		gotoxy(60,23);
		cout<<"Press 0 to exit";
		count=0;
		counter=0;
		ifstream inf1("Counter.txt");
		inf1>>count;
		inf1.close();
		ofstream outf1("Doctor.txt",ios::app);
		ofstream outf2("Counter.txt");
		dr_id=-1;
		gotoxy(2,1);
		cout<<"Doctor id";
		gotoxy(15,1);
		cout<<"Name";
		gotoxy(35,1);
		cout<<"Department";
		gotoxy(52,1);
		cout<<"Day";
		gotoxy(65,1);
		cout<<"Timing";
		while(dr_id!=0)
		{
		gotoxy(5,counter+2);
		cin>>dr_id;
		if(dr_id==0)
		break;
		dupli=0;
		ifstream inf2("Doctor.txt");
		while(inf2>>temp_id)
		{
		  inf2>>dr_nm>>special>>day>>time;
		 if(temp_id==dr_id)
		 {
		  dupli=1;
		  break;
		 }
		}
		inf2.close();
		if(dupli==1)
		{
		 cout<<"\nDoctor id already exist";
		 getch();
		 break;
		}
		outf1<<dr_id<<"\t";
		gotoxy(13,counter+2);
		cin>>dr_nm;
		outf1<<dr_nm<<"\t";
		gotoxy(35,counter+2);
		cin>>special;
		outf1<<special<<"\t";
		gotoxy(52,counter+2);
		cin>>day;
		outf1<<day<<"\t";
		gotoxy(65,counter+2);
		cin>>time;
		outf1<<time<<"\n";
		counter++;
		count++;
		}
		outf2<<count;
		outf1.close();
		outf2.close();
		}

//============================updateDoctor====================================
	 void Bank :: updateDoctor(void)
	 {
		ofstream outf3("Tempp.txt");
		ifstream inf3("Doctor.txt");
		ifstream inf4("Counter.txt");
		inf4>>count;
		counter=0;
		cout<<"\nEnter the doctor id you want to edit:";
		cin>>edit;
		for(i=1;i<=count;i++)
		{
		  inf3>>dr_id;
		  inf3>>dr_nm;
		  inf3>>special;
		  inf3>>day;
		  inf3>>time;
		  if(edit==dr_id)
		  {
		   counter++;
		   cout<<"\nDoctor id="<<dr_id;
		   cout<<"\nName="<<dr_nm;
		   cout<<"\nDepartment="<<special;
		   cout<<"\nDay="<<day;
		   cout<<"\nTime="<<time;

		  cout<<"\n\nEnter Doctor id:";
		  cout<<dr_id<<"\n";
		  cout<<"Enter Name:";
		  cin>>dr_nm;
		  cout<<"Enter Department:";
		  cin>>special;
		  cout<<"Enter Day:";
		  cin>>day;
		  cout<<"Enter Time:";
		  cin>>time;
		  }
		  outf3<<dr_id<<"\t";
		  outf3<<dr_nm<<"\t";
		  outf3<<special<<"\t";
		  outf3<<day<<"\t";
		  outf3<<time<<"\n";
		}
		if(counter==0)
		{
		 cout<<"\nDoctor not found";
		}
		 outf3.close();
		 inf3.close();
		 inf4.close();

		 ofstream outf4("Doctor.txt");
		 ifstream inf5("Tempp.txt");
		 ifstream inf6("Counter.txt");
		 inf6>>count;
		 for(i=1;i<=count;i++)
		 {
		  inf5>>dr_id;
		  inf5>>dr_nm;
		  inf5>>special;
		  inf5>>day;
		  inf5>>time;

		  outf4<<dr_id<<"\t"<<dr_nm<<"\t"<<special<<"\t"<<day<<"\t"<<time<<"\n";
		 }
		 outf4.close();
		 inf5.close();
		 inf6.close();
		}

//===========================searchDoctor=====================================
	 void Bank :: searchDoctor(void)
	 {
		counter=0;
		ifstream inf7("Doctor.txt");
		ifstream inf8("Counter.txt");
		inf8>>count;
		cout<<"\nEnter the Doctor id you want to search:";
		cin>>search;
		for(i=1;i<=count;i++)
		{
		 inf7>>dr_id;
		 inf7>>dr_nm;
		 inf7>>special;
		 inf7>>day;
		 inf7>>time;
		 if(search==dr_id)
		 {
		  counter++;
		  cout<<"\nDoctor id="<<dr_id;
		  cout<<"\nName="<<dr_nm;
		  cout<<"\nDepartment="<<special;
		  cout<<"\nDay="<<day;
		  cout<<"\nTime="<<time;
		 }
		}
		if(counter==0)
		{
		 cout<<"\nDoctor not found";
		}
		inf7.close();
		inf8.close();
	}

//============================DeleteDoctor====================================
	 void Bank :: deleteDoctor(void)
	 {
		ofstream outf5("Tempo.txt");
		ifstream inf9("Doctor.txt");
		ifstream inf10("Counter.txt");
		inf10>>count;
		dlt_count=0;
		cout<<"\nEnter the doctor id that you want to delete:";
		cin>>dlt;
		for(i=1;i<=count;i++)
		{
		 inf9>>dr_id;
		 inf9>>dr_nm;
		 inf9>>special;
		 inf9>>day;
		 inf9>>time;
		 if(dlt!=dr_id)
		 {
		  dlt_count++;
		  outf5<<dr_id<<"\t";
		  outf5<<dr_nm<<"\t";
		  outf5<<special<<"\t";
		  outf5<<day<<"\t";
		  outf5<<time<<"\n";
		 }
		 }
		outf5.close();
		inf9.close();
		inf10.close();

		if(dlt_count==count)
		{
		 cout<<"Doctor id not found";
		}
		else
		{
		 cout<<"Deleted successfully";
		}

		ofstream outf6("Doctor.txt");
		ifstream inf11("Tempo.txt");
		ifstream inf12("Counter.txt");
		inf12>>count;
		for(i=1;i<=dlt_count;i++)
		{
		 inf11>>dr_id;
		 inf11>>dr_nm;
		 inf11>>special;
		 inf11>>day;
		 inf11>>time;

		 outf6<<dr_id<<"\t";
		 outf6<<dr_nm<<"\t";
		 outf6<<special<<"\t";
		 outf6<<day<<"\t";
		 outf6<<time<<"\n";
		 }
		 outf6.close();
		 inf11.close();
		 inf12.close();

		 ofstream outf7("Counter.txt");
		 outf7<<dlt_count;
		 outf7.close();

		}

//============================viewDoctor======================================
	 void Bank :: viewDoctor(void)
	 {
		ifstream inf13("Doctor.txt");
		ifstream inf14("Counter.txt");
		inf14>>count;
		counter=2;
		cout<<"===============================================================================\n";
		gotoxy(1,2);
		cout<<"Doctor id";
		gotoxy(15,2);
		cout<<"Name";
		gotoxy(35,2);
		cout<<"Department";
		gotoxy(55,2);
		cout<<"Day";
		gotoxy(72,2);
		cout<<"Timing";
		cout<<"\n===============================================================================";
		for(i=1;i<=count;i++)
		{
		counter++;
		inf13>>dr_id;
		inf13>>dr_nm;
		inf13>>special;
		inf13>>day;
		inf13>>time;
		gotoxy(2,counter+1);
		cout<<dr_id;
		gotoxy(15,counter+1);
		cout<<dr_nm;
		gotoxy(35,counter+1);
		cout<<special;
		gotoxy(55,counter+1);
		cout<<day;
		gotoxy(72,counter+1);
		cout<<time;
		}
		cout<<"\n===============================================================================";
		getch();
		clrscr();
		inf13.close();
		inf14.close();
	}


//==============================AppointmentMenu=================================

  void Bank :: appointmentMenu(void)
  {
	j=1;
	while(j!=0)
       {
	cout<<"\n==========================APPOINTMENT MODULE====================================";
	cout<<"\n\t\t\t1. Appointment Management:";
	cout<<"\n\t\t\t2. Queue Management:";
	cout<<"\n\t\t\t3. Appointment Search:";
	cout<<"\n\t\t\t4. Appointment Edit & update:";
	cout<<"\n\t\t\t5. Appointment cancel:";
	cout<<"\n\t\t\t6. Back:";
	cout<<"\n\t\t\t7. Exit:";
	cout<<"\n\t\t\t   Enter Choice:";
	cin>>choice;
	clrscr();
	switch(choice)
	{
		case 1:
				addAppointment();
		break;

		case 2:
				viewAppointment();
		break;

		case 3:
				searchAppointment();
		break;

		case 4:
				updateAppointment();
		break;

		case 5:
				deleteAppointment();
		break;

		case 6:
				Bank ob;
				ob.menu();
		 break;

		case 7:
				exit(0);
		break;

		default:
				cout<<"Invalid Choice";
		break;

		}
	j--;
	if(j==0)
	{
	 j++;
	}
       }
	}

//==============================AddAppointment================================
	 void Bank :: addAppointment(void)
	 {
		gotoxy(60,23);
		cout<<"Press 0 to exit";
		count=0;
		counter=0;
		ifstream inf61("Counte.txt");
		inf61>>count;
		inf61.close();
		ofstream outf1("Appoint.txt",ios::app);
		ofstream outf2("Counte.txt");
		appoint_id=-1;
		gotoxy(2,1);
		cout<<"Appoint'id";
		gotoxy(20,1);
		cout<<"Patient'id";
		gotoxy(38,1);
		cout<<"Doctor'id";
		gotoxy(55,1);
		cout<<"Date";
		gotoxy(70,1);
		cout<<"Time";
		cout<<"\n==============================================================================";
		while(appoint_id!=0)
		{
		 counter++;
		 gotoxy(3,counter+2);
		 cin>>appoint_id;
		 if(appoint_id==0)
		  break;
		dupli=0;
		ifstream inf70("Appoint.txt");
		while(inf70>>temp_id)
		{
		  inf70>>pat_id>>dr_id>>date>>time;
		 if(temp_id==appoint_id)
		 {
		  dupli=1;
		  break;
		 }
		}
		inf70.close();
		if(dupli==1)
		{
		 cout<<"\nAppointment id already exist";
		 getch();
		 break;
		}
		outf1<<appoint_id<<"\t";
		 gotoxy(20,counter+2);
		 cin>>pat_id;
		 outf1<<pat_id<<"\t";
		 gotoxy(38,counter+2);
		 cin>>dr_id;
		 outf1<<dr_id<<"\t";

		 gotoxy(55,counter+2);
		 cin>>date;
		 outf1<<date<<"\t";
		 gotoxy(70,counter+2);
		 cin>>time;
		 outf1<<time<<"\n";
		 count++;
		 }
		 outf2<<count;
		 outf1.close();
		 outf2.close();
		}

//==============================ViewAppointment==================================
	 void Bank :: viewAppointment(void)
	 {
		ifstream inf1("Appoint.txt");
		ifstream inf2("Counte.txt");
		inf2>>count;
		counter=1;
		cout<<"\nAppoint'id\tPatient'id\tDoctor'id\tDate\t\tTime";
		cout<<"\n==============================================================================";
		for(i=1;i<=count;i++)
		{
		  inf1>>appoint_id;
		  inf1>>pat_id;
		  inf1>>dr_id;
		  inf1>>date;
		  inf1>>time;

		  counter++;
		  gotoxy(3,counter+2);
		  cout<<appoint_id;
		  gotoxy(20,counter+2);
		  cout<<pat_id;
		  gotoxy(35,counter+2);
		  cout<<dr_id;
		  gotoxy(48,counter+2);
		  cout<<date;
		  gotoxy(65,counter+2);
		  cout<<time;
		}
		cout<<"\n==============================================================================";
		getch();
		clrscr();
		inf1.close();
		inf2.close();
	}

//==============================searchAppointment================================
	 void Bank :: searchAppointment(void)
	 {
		ifstream inf3("Appoint.txt");
		ifstream inf4("Counte.txt");
		inf4>>count;
		counter=0;
		cout<<"Enter the appointment id that you have to search:";
		cin>>search;
		for(i=1;i<=count;i++)
		{
		 inf3>>appoint_id;
		 inf3>>pat_id;
		 inf3>>dr_id;
		 inf3>>date;
		 inf3>>time;

		 if(search==appoint_id)
		 {
		 counter++;
		 cout<<"\nAppointment id="<<appoint_id;
		 cout<<"\nPatient id="<<pat_id;
		 cout<<"\nDoctor id="<<dr_id;
		 cout<<"\nDate="<<date;
		 cout<<"\nTime="<<time;
		 }
		}
		if(counter==0)
		{
		 cout<<"Appointment id not found";
		}
		getch();
		clrscr();
		inf3.close();
		inf4.close();
	}

//=========================updateAppointment==================================
	 void Bank :: updateAppointment(void)
	 {
		ifstream inf5("Appoint.txt");
		ifstream inf6("Counte.txt");
		ofstream outf4("Tempoo.txt");
		inf6>>count;
		counter=0;
		cout<<"Enter the appointment id that you want to edit:";
		cin>>edit;
		for(i=1;i<=count;i++)
		{
		   inf5>>appoint_id;
		   inf5>>pat_id;
		   inf5>>dr_id;
		   inf5>>date;
		   inf5>>time;

		   if(edit==appoint_id)
		   {
		    counter++;
		    cout<<"\nAppointment id="<<appoint_id;
		    cout<<"\nPatient id="<<pat_id;
		    cout<<"\nDoctor id="<<dr_id;
		    cout<<"\nDate="<<date;
		    cout<<"\nTime="<<time;

		    cout<<"\nAppointment id=";
		    cout<<appoint_id<<"\n";
		    cout<<"Patient id=";
		    cin>>pat_id;
		    cout<<"Doctor id=";
		    cin>>dr_id;
		    cout<<"Date=";
		    cin>>date;
		    cout<<"Time=";
		    cin>>time;
		   }
		    outf4<<appoint_id<<"\t";
		    outf4<<pat_id<<"\t";
		    outf4<<dr_id<<"\t";
		    outf4<<date<<"\t";
		    outf4<<time<<"\n";
		    }
		    if(counter==0)
		    {
		     cout<<"Appointment of Doctor not found";
		    }
		    outf4.close();
		    inf5.close();
		    inf6.close();

		    ofstream outf5("Appoint.txt");
		    ifstream inf7("Tempoo.txt");
		    ifstream inf8("Counte.txt");
		    inf8>>count;
		    for(i=1;i<=count;i++)
		    {
		     inf7>>appoint_id;
		     inf7>>pat_id;
		     inf7>>dr_id;
		     inf7>>date;
		     inf7>>time;

		     outf5<<appoint_id<<"\t";
		     outf5<<pat_id<<"\t";
		     outf5<<dr_id<<"\t";
		     outf5<<date<<"\t";
		     outf5<<time<<"\n";
		     }
		     outf5.close();
		     inf7.close();
		     inf8.close();
			}

//=============================deleteAppointment==============================
	 void Bank :: deleteAppointment(void)
	 {
		ifstream inf9("Appoint.txt");
		ifstream inf10("Counte.txt");
		ofstream outf6("Tempor.txt");
		inf10>>count;
		dlt_count=0;
		cout<<"\nEnter the appointment id that you want to delete:";
		cin>>dlt;
		for(i=1;i<=count;i++)
		{
		 inf9>>appoint_id;
		 inf9>>pat_id;
		 inf9>>dr_id;
		 inf9>>date;
		 inf9>>time;
		  if(appoint_id!=dlt)
		  {
		   dlt_count++;
		   outf6<<appoint_id<<"\t";
		   outf6<<pat_id<<"\t";
		   outf6<<dr_id<<"\t";
		   outf6<<date<<"\t";
		   outf6<<time<<"\n";
		  }
		 }
		 inf9.close();
		 inf10.close();
		 outf6.close();

		 if(dlt_count==count)
		 {
		  cout<<"Appointment id is not found";
		 }
		 else
		 {
		  cout<<"Deleted Successfully";
		 }

		 ifstream inf11("Tempor.txt");
		 ifstream inf12("Counte.txt");
		 ofstream outf7("Appoint.txt");
		 inf12>>count;
		 for(i=1;i<=dlt_count;i++)
		 {
		  inf11>>appoint_id;
		  inf11>>pat_id;
		  inf11>>dr_id;
		  inf11>>date;
		  inf11>>time;

		  outf7<<appoint_id<<"\t";
		  outf7<<pat_id<<"\t";
		  outf7<<dr_id<<"\t";
		  outf7<<date<<"\t";
		  outf7<<time<<"\n";
		 }
		 inf11.close();
		 inf12.close();
		 outf7.close();

		 ofstream outf8("Counte.txt");
		 outf8<<dlt_count;
		 outf8.close();
		}



//=================================billingMenu================================
  void Bank :: billingMenu(void)
  {
	j=1;
	while(j!=0)
       {
	cout<<"\n==========================BILLING MODULE====================================";
	cout<<"\n\t\t\t1. Generate Bill:";
	cout<<"\n\t\t\t2. Print Bill:";
	cout<<"\n\t\t\t3. Back:";
	cout<<"\n\t\t\t4. Exit:";
	cout<<"\n\t\t\t   Enter Choice:";
	cin>>choice;
	clrscr();
	switch(choice)
	{
		case 1:
				generateBill();
		break;

		case 2:
				viewBill();
		break;

		 case 3:
				Bank ob;
				ob.menu();
		 break;

		 case 4:
				exit(0);
		 break;

		 }
	j--;
	if(j==0)
	{
	 j++;
	}
       }
	}

//=============================generateBill===================================
	 void Bank :: generateBill(void)
	 {
		ofstream outf1("bill.txt",ios::app);

		cout<<"Enter patient id:";
		cin>>pat;


		counter=0;

		cout<<"Patient name:";
		ifstream inf1("Patient_Form.txt");
		while(inf1>>pat_id>>pat_nm>>age>>gender>>disease>>dr_nm)
		{

		if(pat_id==pat)
		{
		counter++;
		cout<<pat_nm<<endl;
		outf1<<pat_id<<"\t"<<pat_nm<<"\t";
		break;
		}
		}
		inf1.close();

		ifstream inf21("Patient_Form.txt");
		ofstream outf11("Despatch.txt");

		while(inf21>>pat_id>>pat_nm>>age>>gender>>disease>>dr_nm)
		{
		 if(pat_id==pat)
		 {
		  outf11<<pat_id<<"\t";
		  outf11<<pat_nm<<"\t";
		  outf11<<age<<"\t";
		  outf11<<gender<<"\t";
		  outf11<<disease<<"\t";
		  outf11<<dr_nm<<"\n";
		 }
		}
		outf11.close();
		inf21.close();

		if(counter==0)
		{
		cout<<"wrong patient id\n";
		getch();
		exit(0);
		}

		cout<<"Enter doctor id:";
		cin>>dr;

		counter=0;

		cout<<"Doctor name:";
		ifstream inf2("Doctor.txt");
		while(inf2>>dr_id>>dr_nm>>special>>day>>time)
		{

		if(dr_id==dr)
		{
		counter++;
		cout<<dr_nm<<endl;
		outf1<<dr<<"\t"<<dr_nm<<"\t";
		 break;
		}
		}
		 inf2.close();

		 if(counter==0)
		{
		 cout<<"wrong doctor id\n";
		 getch();
		 exit(0);
		}

		cout<<"Enter no. of days patient admitted:";
		cin>>n_day;
		outf1<<n_day<<"\t";

		cout<<"Enter room rent:";
		cin>>room;
		outf1<<room<<"\t";

		cout<<"Enter medicine rate:";
		cin>>med;
		outf1<<med<<"\t";

		cout<<"Enter fooding rate:";
		cin>>food;
		outf1<<food<<"\t";

		total=(n_day*room+med+food);
		outf1<<total<<"\t";

		gst=(total*5)/100;
		t_bill=total+gst;
		outf1<<t_bill<<endl;

		outf1.close();

	 }

//=============================viewBill=======================================
	 void Bank :: viewBill(void)
	 {
		Bank();
		cout<<"\n==========================Billing Module=================================";

		ifstream inf3("bill.txt");
		while(inf3>>pat>>pat_nm>>dr>>dr_nm>>n_day>>room>>med>>food>>total>>t_bill)
		{

		gotoxy(3,6);
		cout<<"Patient id="<<pat;
		gotoxy(35,6);
		cout<<"Patient name="<<pat_nm;
		gotoxy(3,7);
		cout<<"Doctor id="<<dr;
		gotoxy(35,7);
		cout<<"Doctor name="<<dr_nm;
		gotoxy(3,8);
		cout<<"Room rent="<<room;
		gotoxy(3,9);
		cout<<"Medicine="<<med;
		gotoxy(3,10);
		cout<<"Fooding="<<food;
		gotoxy(3,11);
		cout<<"CGST=2.5%";
		gotoxy(3,12);
		cout<<"SGST=2.5%";
		gotoxy(1,13);
		cout<<"============================================================================";
		gotoxy(35,14);
		cout<<"Total=";
		gotoxy(42,14);
		cout<<t_bill;
		gotoxy(1,15);
		cout<<"============================================================================";
		getch();
		}
		inf3.close();
	 }



//===============================InventoryMenu================================
  void Bank :: inventoryMenu(void)
  {
	j=1;
	while(j!=0)
       {
	cout<<"\n===========================MEDIICAL INVENTORY================================";
	cout<<"\n\t\t\t1. Input Inventory:";
	cout<<"\n\t\t\t2. Search Inventory:";
	cout<<"\n\t\t\t3. Edit & update Inventory:";
	cout<<"\n\t\t\t4. Delete Inventory:";
	cout<<"\n\t\t\t5. Inventory List:";
	cout<<"\n\t\t\t6. Back:";
	cout<<"\n\t\t\t7. Exit:";
	cout<<"\n\t\t\t   Enter Choice:";
	cin>>choice;
	clrscr();
	switch(choice)
	{
		case 1:
				addInventory();
		break;

		case 2:
				searchInventory();
		break;

		case 3:
				updateInventory();
		break;

		case 4:
				deleteInventory();
		break;

		case 5:
				viewInventory();
		break;

		case 6:
				Bank ob;
				ob.menu();
		 break;

		case 7:
				exit(0);
		break;

		default:
				cout<<"Invalid choice";
		break;


	}
	j--;
	if(j==0)
	{
	 j++;
	}
       }
	}

//===============================addInventory=================================
	 void Bank :: addInventory(void)
	 {
		gotoxy(60,23);
		cout<<"Press 0 to exit";
		count=0;
		counter=0;
		ifstream inf21("counting.txt");
		inf21>>count;
		inf21.close();
		ofstream outf10("Inventory.txt",ios::app);
		ofstream outf11("Counting.txt");
		gotoxy(1,2);
		cout<<"Code";
		gotoxy(13,2);
		cout<<"Item Name";
		gotoxy(35,2);
		cout<<"Quantity";
		gotoxy(55,2);
		cout<<"Rate";
		gotoxy(70,2);
		cout<<"Amount";
		cout<<"\n==============================================================================\n";
		code=-1;
		while(code!=0)
		{
		 gotoxy(3,counter+4);
		 cin>>code;
		 if(code==0)
		 break;
		 dupli=0;
		ifstream inf50("Inventory.txt");
		while(inf50>>temp_id)
		{
		  inf50.ignore(1000,'\n');
		 if(temp_id==code)
		 {
		  dupli=1;
		  break;
		 }
		}
		inf50.close();
		if(dupli==1)
		{
		 cout<<"\nInventory already exist";
		 getch();
		 break;
		}
		 outf10<<code<<"\t";
		 gotoxy(13,counter+4);
		 cin>>item_name;
		 outf10<<item_name<<"\t";
		 gotoxy(35,counter+4);
		 cin>>qty;
		 outf10<<qty<<"\t";
		 gotoxy(55,counter+4);
		 cin>>rt;
		 outf10<<rt<<"\t";
		 gotoxy(70,counter+4);
		 amt=qty*rt;
		 cout<<amt;
		 outf10<<amt<<"\n";
		 counter++;
		 count++;
		 }
		 outf11<<count;
		 outf11.close();
		 outf10.close();
		}

//==============================searchInventory===============================
	 void Bank :: searchInventory(void)
	 {
		ifstream inf20("Inventory.txt");
		ifstream inf22("Counting.txt");
		inf22>>count;
		counter=0;

		cout<<"Enter to search the inventory:";
		cin>>search;
		for(i=1;i<=count;i++)
		{
		 inf20>>code;
		 inf20>>item_name;
		 inf20>>qty;
		 inf20>>rt;
		 inf20>>amt;

		 if(search==code)
		 {
		  counter++;
		  cout<<"\nCode="<<code;
		  cout<<"\nItem name="<<item_name;
		  cout<<"\nQuantity="<<qty;
		  cout<<"\nRate="<<rt;
		  cout<<"\nAmount="<<amt;
		  }
		 }
		  if(counter==0)
		  {
		   cout<<"\nInventory not found";
		  }
		  getch();
		  inf20.close();
		  inf22.close();
		}

//===============================updateInventory==============================
	 void Bank :: updateInventory(void)
	 {
		ifstream inf23("Inventory.txt");
		ifstream inf24("Counting.txt");
		ofstream outf25("Tinventory.txt");
		inf24>>count;
		counter=0;

		cout<<"Enter the inventory to edit:";
		cin>>edit;

		for(i=1;i<=count;i++)
		{
		  inf23>>code;
		  inf23>>item_name;
		  inf23>>qty;
		  inf23>>rt;
		  inf23>>amt;

		  if(edit==code)
		  {
		   counter++;
		   cout<<"\nCode="<<code;
		   cout<<"\nItem name="<<item_name;
		   cout<<"\nQuantity="<<qty;
		   cout<<"\nRate="<<rt;
		   cout<<"\nAmount="<<amt;

		   cout<<"\n\nCode=";
		   cout<<code<<"\n";
		   cout<<"Item name=";
		   cin>>item_name;
		   cout<<"Quantity=";
		   cin>>qty;
		   cout<<"Rate=";
		   cin>>rt;
		   amt=qty*rt;
		   cout<<"Amount="<<amt;
		  }
		  getch();
		  outf25<<code<<"\t";
		  outf25<<item_name<<"\t";
		  outf25<<qty<<"\t";
		  outf25<<rt<<"\t";
		  outf25<<amt<<"\n";
		 }
		 if(counter==0)
		 {
		  cout<<"\nInventory not found";
		 }
		 inf23.close();
		 inf24.close();
		 outf25.close();

		 ofstream outf26("Inventory.txt");
		 ifstream inf27("Counting.txt");
		 ifstream inf28("Tinventory.txt");
		 inf27>>count;
		 for(i=1;i<=count;i++)
		 {
		  inf28>>code;
		  inf28>>item_name;
		  inf28>>qty;
		  inf28>>rt;
		  inf28>>amt;

		  outf26<<code<<"\t";
		  outf26<<item_name<<"\t";
		  outf26<<qty<<"\t";
		  outf26<<rt<<"\t";
		  outf26<<amt<<"\n";
		 }
		 outf26.close();
		 inf27.close();
		 inf28.close();
		}

//==============================deleteInventory===============================
	 void Bank :: deleteInventory(void)
	 {
		ifstream inf29("Inventory.txt");
		ifstream inf30("Counting.txt");
		ofstream outf31("DelInventory.txt");
		inf30>>count;
		dlt_count=0;

		cout<<"Enter the inventory code to delete:";
		cin>>dlt;

		for(i=1;i<=count;i++)
		{
		 inf29>>code;
		 inf29>>item_name;
		 inf29>>qty;
		 inf29>>rt;
		 inf29>>amt;

		 if(dlt!=code)
		 {
		  dlt_count++;
		  outf31<<code<<"\t";
		  outf31<<item_name<<"\t";
		  outf31<<qty<<"\t";
		  outf31<<rt<<"\t";
		  outf31<<amt<<"\n";
		 }
		}

		inf29.close();
		inf30.close();
		outf31.close();

		if(dlt_count==count)
		{
		 cout<<"Inventory not exist";
		}
		else
		{
		 cout<<"Successfully Deleted";
		}

		ifstream inf32("DelInventory.txt");
		ifstream inf33("Counting.txt");
		ofstream outf34("Inventory.txt");
		inf33>>count;
		for(i=1;i<=dlt_count;i++)
		{
		 inf32>>code;
		 inf32>>item_name;
		 inf32>>qty;
		 inf32>>rt;
		 inf32>>amt;

		 outf34<<code<<"\t";
		 outf34<<item_name<<"\t";
		 outf34<<qty<<"\t";
		 outf34<<rt<<"\t";
		 outf34<<amt<<"\n";
		}
		inf32.close();
		inf33.close();
		outf34.close();

		ofstream outf35("Counting.txt");
		outf35<<dlt_count;
		outf35.close();
	}

//==============================viewInventory====================================
	 void Bank :: viewInventory(void)
	 {
		ifstream inf13("Inventory.txt");
		ifstream inf14("Counting.txt");
		inf14>>count;
		counter=0;
		cout<<"================================================================================\n";
		gotoxy(1,2);
		cout<<"Code";
		gotoxy(15,2);
		cout<<"Item Name";
		gotoxy(35,2);
		cout<<"Quantity";
		gotoxy(55,2);
		cout<<"Rate";
		gotoxy(70,2);
		cout<<"Amount";
		cout<<"\n================================================================================";
		for(i=1;i<=count;i++)
		{
		inf13>>code;
		inf13>>item_name;
		inf13>>qty;
		inf13>>rt;
		inf13>>amt;
		 gotoxy(1,counter+4);
		 cout<<code;
		 gotoxy(15,counter+4);
		 cout<<item_name;
		 gotoxy(35,counter+4);
		 cout<<qty;
		 gotoxy(55,counter+4);
		 cout<<rt;
		 gotoxy(70,counter+4);
		 cout<<amt;
		 counter++;
		}
		cout<<"\n================================================================================\n";
		getch();
		inf13.close();
		inf14.close();
	}



 /* case 6:
	j=1;
	while(j!=0)
       {
	cout<<"\n========================REPORTS=================================================";
	cout<<"\n1. Daily Patient Report:";
	cout<<"\n2. Doctors Duty Report:";
	cout<<"\n3. Appointment Summary Report:";
	cout<<"\n4. Billing / Revenue Report:";
	cout<<"\n5. Discharge Summary Report:";
	cout<<"\n6. Back:";
	cout<<"\n7. Exit:";
	cout<<"\nEnter choice:";
	cin>> ch7;
	clrscr();
	switch(ch7)
	{
		case 1:
		l
	 case 1:
	       cout<<"=================================Patient Report=================================\n";
	       gotoxy(35,2);
	       cout<<"Date=";
	       gotoxy(40,2);
	       cin>>dt;
	       cout<<"================================================================================\n";
	       ifstream inf1("Patient_Form.txt");
	       ifstream inf2("count.txt");
	       inf2>>n;
	       c=0;
	       gotoxy(1,4);
	       cout<<"ID";
	       gotoxy(20,4);
	       cout<<"Name";
	       gotoxy(40,4);
	       cout<<"Disease";
	       gotoxy(60,4);
	       cout<<"Doctor";
	       cout<<"\n================================================================================\n";
	       for(i=1;i<=n;i++)
	       {
		inf1>>pid;
		inf1>>pnm;
		inf1>>dis;
		inf1>>assign;
		gotoxy(1,c+6);
		cout<<pid;
		gotoxy(20,c+6);
		cout<<pnm;
		gotoxy(40,c+6);
		cout<<dis;
		gotoxy(60,c+6);
		cout<<assign;
		c++;
	       }
	       cout<<"\n================================================================================\n";
	       gotoxy(35,c+7);
	       cout<<"Total patient="<<c<<endl;
	       cout<<"================================================================================\n";
	       getch();
	       inf1.close();
	       inf2.close();
	 break;

	 case 2:

	 break;

	 case 3:
	 break;

	 case 4:
	 break;

	 case 5:
	 break;

	 case 6:
		Bank ob;
		ob.menu();
	 break;

	 case 7:
		exit(0);
	 break;
	}
	y--;
	if(y==0)
	{
	 y++;
	}
       }
  break;*/

//====================================MAIN====================================
void main()
{
 clrscr();
 Bank ob;
 ob.menu();
 getch();
}

