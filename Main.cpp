/*
Scenario: 7

You have been tasked with developing an advanced Online Exam System in C++ for educational institutions. This system should incorporate various object-oriented programming constructs and principles,
including constructors, inheritance, polymorphism, exception handling, and file handling.
Task: Design and implement the Online Exam System with the following features:
a.    Create a base class Exam that represents an exam. It should have attributes like examID, title, duration, and questions. Implement constructors, accessors, and mutators as needed.
b.    Create derived classes ObjectiveExam and SubjectiveExam that inherit from the Exam class. Each derived class should have its own unique attributes and methods. For example,
 an ObjectiveExam may have attributes like multipleChoiceQuestions and options, while a SubjectiveExam may include attributes like essayQuestions and wordLimit.
c.    Implement dynamic binding and polymorphism by defining virtual functions in the base class and overriding them in the derived classes. For example, create a virtual function conductExam()
 that simulates taking an exam based on the exam type (objective or subjective).
d.    Implement exception handling to manage runtime errors. Handle exceptions when a student attempts to submit an incomplete exam, when there are not enough questions in the question bank, or when an
 instructor tries to modify a completed exam.
e.    Develop a file handling system to store exam data and student responses securely. Implement encryption and decryption mechanisms for data storage. Create functions for saving exam details and
responses to files and loading data from files, ensuring data remains encrypted.
f.    Implement user roles for students, instructors, and administrators. Students should be able to take exams, instructors should be able to create and manage exams, and administrators should
 oversee the system's overall functionality.
g.    Create a user-friendly interface for students to access and take exams, for instructors to create and manage exams, and for administrators to monitor the system. Ensure the interface provides
 a secure and seamless online exam experience.
*/
#include<iostream>
#include<fstream>
#include<iomanip>
#include<conio.h>
#include<vector>
using namespace std;
int s_setpaper=0;
int s_attendexam=0;
int s_correctpaper=0;
int s_viewresult=0;
int o_setpaper=0;
int o_attendexam=0;
int o_correctpaper=0;
int o_viewresult=0;
//BASE CLASS
class exam
{
protected:
    	string exam_id,title,questions,answers,duration;
    	int mark;
public:
    virtual void Start_Program()
    	{
     	cout<<"Starting...";
    	}
    void Decided ()
    	{
        	cout<<"THANKYOU FOR USING OUR SYSTEM!!";
    	}
   	void Thank()
   	{
        	cout<<setfill('*')<<setw(206);
        	cout<<endl<<"Enter '0' for continue any other CHARACTER to EXIT";
   	}
   	void get_details()
   	{
       	cin.ignore();
       	cout<<"EXAM ID   :";
       	getline(cin,exam_id);
       	cout<<"TITLE 	:";
       	getline(cin,title);
       	cout<<"DURATION  :";
       	getline(cin,duration);
   	}
   	void obj_details()
   	{
       	string temp;
       	ifstream obj_ptr("objective_details.txt");
       	while(getline(obj_ptr,temp))
       	{
           	cout<<temp<<endl;
       	}
       	obj_ptr.close();
   	}
   	void subj_details()
   	{
       	string temp;
       	ifstream subj_ptr("subjective_details.txt");
       	while(getline(subj_ptr,temp))
       	{
           	cout<<temp<<endl;
       	}
       	subj_ptr.close();
   	}
   	virtual void startup()
    	{
    	    int temp;
    	    ifstream pointer1("subj_status.txt");
    	    ifstream pointer2("obj_status.txt");
    	    pointer1>>temp;
    	    s_setpaper=temp;
    	    pointer1>>temp;
    	    s_attendexam=temp;
    	    pointer1>>temp;
    	    s_correctpaper=temp;
    	    s_viewresult=temp;
            pointer2>>temp;
            o_setpaper=temp;
            pointer2>>temp;
            o_attendexam=temp;
            pointer2>>temp;
            o_correctpaper=temp;
            pointer2>>temp;
            o_viewresult=temp;
            pointer1.close();
            pointer2.close();
    	}
    virtual void endup()
   	{
            ofstream pointer_obj("obj_status.txt");
            ofstream pointer_subj("subj_status.txt");
            pointer_subj<<s_setpaper<<endl;
            pointer_subj<<s_attendexam<<endl;
            pointer_subj<<s_correctpaper<<endl;
            pointer_subj<<s_viewresult<<endl;
            pointer_obj<<o_setpaper<<endl;
            pointer_obj<<o_attendexam<<endl;
            pointer_obj<<o_correctpaper<<endl;
            pointer_obj<<o_viewresult<<endl;
            pointer_subj.close();
            pointer_obj.close();

   	}
};
//OBJECTIVE(derived)
class objective:virtual public exam
{
    private:
	int option,n,i,j;
	string variable;
	public:
	void obj_get_details()
	{
    	get_details();
    	ofstream obj_ptr("objective_details.txt");
    	obj_ptr<<"EXAM TYPE: OBJECTIVE\n";
    	obj_ptr<<"EXAM ID  : "<<exam_id<<endl;
    	obj_ptr<<"TITLE	   : "<<title<<endl;
    	obj_ptr<<"DURATION : "<<duration<<endl;
    	obj_ptr.close();
	}
	void obj_Set_Paper()
    	{
        	cout<<"Enter Exam Details:\n";
        	obj_get_details();
        	ofstream pointer("objective_question.txt");
        	ofstream cpointer("choice.txt");
        	go_again:
            {
        	     cout<<"Enter number of questions:";
        	cin>>n;
        	cout<<"Enter number of options for each questions:";
        	cin>>option;
        	cpointer<<option<<endl;
        	cin.ignore();
        	cout<<"(NOTE:QUESTION SHOULD BE IN AN SINGLE LINE)\n";
        	try
        	{
            for(i=1;i<=n;i++)
        	{
            	cout<<"Enter question no."<<i<<": ";
            	getline(cin,questions);
                if(questions.empty())
                {
                    throw 1;
                }
            	pointer<<questions<<endl;
            	for(j=1;j<=option;j++)
            	{
                	cout<<"Enter option no."<<j<<": ";
                	getline(cin,variable);
                	cpointer<<variable<<endl;
            	}
        	}
        	Thank();
        	pointer.close();
        	cpointer.close();
        	o_setpaper=1;
            }

        	catch(int n)
        	{
                cout<<"Questions insufficient for question bank....."<<endl;
                cout<<"NOW Enter questions validly...\n";
                goto go_again;
        	}
            }
    	}
    	void obj_Attend_Exam()
    	{
    	    cout<<endl;
    	    cout<<setfill('*')<<setw(72)<<""<<"EXAM STARTED"<<setw(72)<<"";
    	    cout<<endl;
    	    obj_details();
        	ifstream cpointer("choice.txt");
        	ifstream pointer1("objective_question.txt");
        	ofstream pointer2("objective_answer.txt");
        	cpointer>>option;
        	cpointer.ignore();
        	cin.ignore();
        	try
        	{
        	while(getline(pointer1,questions))
        	{
            	cout<<"Question: "<<questions<<endl;
            	cout<<"OPTIONS : "<<endl;
            	for(j=1;j<=option;j++)
            	{
                	getline(cpointer,variable);
                	cout<<j<<") "<<variable<<endl;
            	}
            	cout<<endl<<"Enter the correct option(The number of the option): ";
            	getline(cin,answers);
            	if(answers.empty())
                {
                    throw 1;
                }
            	pointer2<<answers<<endl;
        	}
        	pointer1.close();
        	pointer2.close();
        	cpointer.close();
        	Thank();
        	o_attendexam=1;
        	}
        	catch(int n)
        	{
        	    cout<<"YOU INVLOVED IN AN MALL PRACTICE"<<endl;
        	    cout<<" Better luck next time...";
        	    endup();
        	    exit(0);
        	}

    	}
    	void obj_Correct_Paper()
    	{

            obj_details();
        	ifstream cpointer("choice.txt");
        	ifstream pointer1("objective_question.txt");
        	ifstream pointer2("objective_answer.txt");
        	ofstream pointer3("objective_result.txt");
        	cpointer>>option;
        	cpointer.ignore();
        	i=1;
        	while(getline(pointer1,questions))
        	{
        	getline(pointer2,answers);
        	cout<<"Question no."<<i++<<": "<<questions<<endl;
        	cout<<"OPTIONS:"<<endl;

         	for(j=1;j<=option;j++)
            	{
                	getline(cpointer,variable);
                	cout<<j<<") "<<variable<<endl;
            	}
        	cout<<"Answer selected:"<<answers<<endl;
        	cout<<"Enter mark for this question:";
        	cin>>mark;
        	pointer3<<mark<<endl;
        	}
        	pointer1.close();
        	pointer2.close();
        	pointer3.close();
        	cpointer.close();
        	Thank();
        	o_correctpaper=1;
    	}
    	void obj_View_Result()
    	{

        	obj_details();
        	ifstream cpointer("choice.txt");
        	ifstream pointer1("objective_question.txt");
        	ifstream pointer2("objective_answer.txt");
        	ifstream pointer3("objective_result.txt");
        	cpointer>>option;
        	cpointer.ignore();
        	int view_count=1;
        	while(getline(pointer1,questions))
        	{
        	getline(pointer2,answers);
        	pointer3>>mark;
        	cout<<endl<<"QUESTION NO."<<view_count++<<": "<<questions<<endl;
        	cout<<"OPTIONS:"<<endl;
        	for(i=1;i<=option;i++)
            	{
                	getline(cpointer,variable);
                	cout<<i<<") "<<variable<<endl;
            	}
        	cout<<"Answer selected: "<<answers<<endl;
        	cout<<"Marks alloted:"<<mark<<endl;
        	}
        	pointer1.close();
        	pointer2.close();
        	pointer3.close();
        	cpointer.close();
        	o_viewresult=1;
        	Thank();
    	}
     	void Start_Program()
     	{
  	cout<<"WELCOME TO THE ONLINE EXAMINATION SYSTEM\n";
     	}


};
//SUBJECTIVE(derived)
class subjective:virtual public exam
{
	private:
	int n,i;
	public:
    	void subj_get_details()
    	{
    	get_details();
    	ofstream subj_ptr("subjective_details.txt");
    	subj_ptr<<"EXAM TYPE: SUBJECTIVE\n";
    	subj_ptr<<"EXAM ID  : "<<exam_id<<endl;
    	subj_ptr<<"TITLE	: "<<title<<endl;
    	subj_ptr<<"DURATION : "<<duration<<endl;
    	subj_ptr.close();
    	}
    	void sub_Set_Paper()
    	{
        	cout<<"Enter Exam Details:\n";
        	subj_get_details();
        	ofstream pointer("subjective_question.txt");
        	go_again:
            {
             cout<<"Enter number of questions:";
        	cin>>n;
        	cin.ignore();
        	cout<<"(NOTE:QUESTION SHOULD BE IN AN SINGLE LINE)\n";
        	try
        	{
        	for(i=1;i<=n;i++)
        	{
            	cout<<"enter question no."<<i<<":";
            	getline(cin,questions);
            	if(questions.empty())
                {
                    throw 1;
                }
            	pointer<<questions<<endl;
        	}
        	Thank();
        	pointer.close();
        	s_setpaper=1;
        	}
        	catch(int n)
        	{
                cout<<"Questions insufficient for question bank....."<<endl;
                cout<<"NOW Enter questions validly...\n";
                goto go_again;
        	}
            }

    	}
    	void sub_Attend_Exam()
    	{
            cout<<endl;
    	    cout<<setfill('*')<<setw(72)<<""<<"EXAM STARTED"<<setw(72)<<"";
    	    cout<<endl;
        	subj_details();
        	ifstream pointer1("subjective_question.txt");
        	ofstream pointer2("subjective_answer.txt");
            cin.ignore();
        	int countq=1;
        	try
        	{
        	while(getline(pointer1,questions))
        	{
            	cout<<"Question number "<<countq++<<": "<<questions;
            	cout<<endl<<"Answer the question in a line:";
            	getline(cin,answers);
                if(answers.empty())
                {
                    throw 1;
                }
            	pointer2<<answers<<endl;
        	}
        	pointer1.close();
        	pointer2.close();
        	Thank();
        	s_attendexam=1;
        	}
        	catch(int n)
        	{
        	    cout<<"YOU INVLOVED IN AN MALL PRACTICE"<<endl;
        	    cout<<" Better luck next time...";
        	    endup();
        	    exit(0);
        	}

    	}
    	void sub_Correct_Paper()
    	{

        	subj_details();
        	ifstream pointer1("subjective_question.txt");
        	ifstream pointer2("subjective_answer.txt");
        	ofstream pointer3("subjective_result.txt");
        	i=1;
        	while(getline(pointer1,questions))
        	{
        	getline(pointer2,answers);
        	cout<<"Question "<<i<<": "<<questions<<endl;
        	cout<<"Ans:"<<answers<<endl;
        	cout<<"Enter mark for this question:";
        	cin>>mark;
        	pointer3<<mark<<endl;
        	}
        	pointer1.close();
        	pointer2.close();
        	pointer3.close();
        	Thank();
        	s_correctpaper=1;
    	}
    	void sub_View_Result()
    	{

        	subj_details();
        	ifstream pointer1("subjective_question.txt");
        	ifstream pointer2("subjective_answer.txt");
        	ifstream pointer3("subjective_result.txt");
        	int view_count=1;
        	while(getline(pointer1,questions))
        	{
        	getline(pointer2,answers);
        	pointer3>>mark;
        	cout<<"QUESTION NO."<<view_count++<<": "<<questions<<endl;
        	cout<<"Answer written: "<<answers<<endl;
        	cout<<"Marks alloted:"<<mark<<endl;
        	}
        	pointer1.close();
        	pointer2.close();
        	pointer3.close();
        	Thank();
        	s_viewresult=1;
    	}
    	void startup()
    	{
    	    int temp;
    	    ifstream pointer1("subj_status.txt");
    	    ifstream pointer2("obj_status.txt");
    	    pointer1>>temp;
    	    s_setpaper=temp;
    	    pointer1>>temp;
    	    s_attendexam=temp;
    	    pointer1>>temp;
    	    s_correctpaper=temp;
    	    s_viewresult=temp;
            pointer2>>temp;
            o_setpaper=temp;
            pointer2>>temp;
            o_attendexam=temp;
            pointer2>>temp;
            o_correctpaper=temp;
            pointer2>>temp;
            o_viewresult=temp;
            pointer1.close();
            pointer2.close();
    	}
    	void endup()
    	{
   	    	        ofstream pointer_obj("obj_status.txt");
                 	ofstream pointer_subj("subj_status.txt");
                 	pointer_subj<<s_setpaper<<endl;
                 	pointer_subj<<s_attendexam<<endl;
                 	pointer_subj<<s_correctpaper<<endl;
                 	pointer_subj<<s_viewresult<<endl;
                 	pointer_obj<<o_setpaper<<endl;
                 	pointer_obj<<o_attendexam<<endl;
                 	pointer_obj<<o_correctpaper<<endl;
                 	pointer_obj<<o_viewresult<<endl;
                 	pointer_subj.close();
                 	pointer_obj.close();
   	    }
};
//LOGIN(derived)
class login:public subjective,public objective
{
	private:
 	int choice,choice1,choice2,stat,change;
 	string passcode,Teacher_Pass="iamteacher",Student_Pass="iamstudent",Admin_Pass="iamadmin";
	public:
    	login()
    	{
        	vector<int> v={1,2,3,4,5};
        	int try_count=0;
        	log:
           {
        	cout<<"\nEnter \n '1' if you are TEACHER \n '2' if you are STUDENT\n '3' if you are ADMINISTRATOR\n";
        	cin>>choice;
        	cin.ignore();
        	if(choice==2)
        	{
            	cout<<"ENTER THE STUDENT'S PASS CODE:\n";
        	}
        	else if(choice==1)
        	{
        	cout<<"ENTER THE TEACHER'S PASS CODE:\n";
        	}
        	else if(choice==3)
        	{
            	cout<<"ENTER THE ADMINISTRATOR'S PASS CODE:\n";
        	}
        	else
        	{
          	cout<<"\nINVALID CHOICE . HERE YOU GO AGAIN..."<<endl;
          	goto log;
        	}
           }
        	try
         	{
         	while(v.size()!=0)  //For each attempt an element from the Vector is popped and when size of vector is Zero No. of attempts are over.
         	{
         	try_count++;
         	v.pop_back();
         	cout<<"ATTEMPT "<<try_count<<":";
         	getline(cin,passcode);
        	if(choice==1)
         	{
             	if(passcode==Teacher_Pass)
             	{
                	verify_teacher();
                	break;
             	}
             	else
             	{
                 	cout<<"INVALID PASSWORD\n";
             	}
         	}

         	else if(choice==2)
         	{
             	if(passcode==Student_Pass)
             	{
                 	verify_student();
                 	break;
             	}
             	else
             	{
                 	cout<<"INVALID PASSWORD\n";
             	}
         	}
         	else if(choice==3)
         	{
              	if(passcode==Admin_Pass)
             	{
                 	verify_admin();
                 	break;
             	}
             	else
             	{
                 	cout<<"INVALID PASSWORD\n";
             	}
         	}
         	}
         	if(try_count>=5)
         	{
             	string x="PLEASE TRY AGAIN LATER";
             	throw x;
         	}
         	}
         	catch(string e)
         	{
             	cout<<"CHANCES OVER....."<<e;
             	endup();
             	exit(0);
         	}
    	}

   	void verify_student()
    	{
            	cout<<"\n\n1. Attend Exam\n2. View Result";
            	cout<<"\nEnter your choice:  ";
            	cin>>choice1;
            	switch(choice1)
            	{
            	case 1:
                	cout<<"\n1. Objective exam\n2. Subjective exam";
                	cout<<"\nEnter your choice:  ";
                	cin>>choice2;
                	if(choice2==1)
                	{
                     	if(o_setpaper==1)
                     	obj_Attend_Exam();
                     	else
                     	{
                            cout<<"\nQuestion paper is not set by the Faculty!! Try again Later";
                            cout<<endl;
                            Thank();
        	                while (true)
                            {
    	              if (_kbhit())
    	               {
                      	char ch = _getch();
                        	if (ch != '0')
        	                {
                          	exit(0);
        	                }
        	                else
        	                {
                        	login n;
                           	}
                     	}
                            }
                	}
                	}
                	else if(choice2==2)
                	{   if(s_setpaper==1)
                     	     sub_Attend_Exam();
                     	else
                     	{
                            cout<<"\nQuestion paper is not set by the Faculty!! Try again Later";
                            cout<<endl;
                            Thank();
        	               while (true)
                            {
    	              if (_kbhit())
    	               {
                      	char ch = _getch();
                        	if (ch != '0')
        	                {
                          	exit(0);
        	                }
        	                else
        	                {
                        	login n;
                           	}
                     	}
        	               }
                	}
                	}
                	else
                	{
                	cout<<"INVALID CHOICE";
                	goto finale;
                	}
                	break;
            	case 2:
                	cout<<"\n1. Objective exam\n2. Subjective exam";
                	cout<<"\nEnter your choice:  ";
                	cin>>choice2;
                	if(choice2==1)
                	{
                      	if(o_correctpaper==1)
                      	    obj_View_Result();
                        else
                     	{
                            cout<<"\nQuestion paper is not corrected by the Faculty!! Try again Later";
                            cout<<endl;
                            Thank();
        	                while (true)
                            {
    	              if (_kbhit())
    	               {
                      	char ch = _getch();
                        	if (ch != '0')
        	                {
                          	exit(0);
        	                }
        	                else
        	                {
                        	login n;
                           	}
                     	}
        	                }
                	}
                	}
                	else if(choice2==2)
                	{
                      	if(o_correctpaper==1)
                      	    sub_View_Result();
                        else
                     	{
                            cout<<"\nQuestion paper is not corrected by the Faculty!! Try again Later";
                            cout<<endl;
                            Thank();
                            while (true)
                                {
    	              if (_kbhit())
    	               {
                      	char ch = _getch();
                        	if (ch != '0')
        	                {
                          	exit(0);
        	                }
        	                else
        	                {
                        	login n;
                           	}
                     	}
                                }
                        }
                	}
                	else
                	{
                	cout<<"INVALID CHOICE";
                	goto finale;
                	}
                	break;
            	default:
                	cout<<"INVALID CHOICE";
                	goto finale;
            	}
            	finale:
            	    {
            	    endup();
                	return;
            	    }
}

   	void verify_teacher()
    	{
            	cout<<"\n\n1. Set Paper\n2. Correct Paper";
            	cout<<"\nEnter your choice:  ";
            	cin>>choice1;
            	switch(choice1)
            	{
            	case 1:
                	cout<<"\n1. Objective exam\n2. Subjective exam";
                	cout<<"\nEnter your choice:  ";
                	cin>>choice2;
                	if(choice2==1)
                	{
                	    if(o_attendexam==1)
                        {
                            cout<<"OOPS... The exam have aldready started";
                            cout<<endl;
                            cout<<"YOU cannot change the questions";
                            cout<<endl;
                            Thank();
                            while (true)
                            {
    	              if (_kbhit())
    	               {
                      	char ch = _getch();
                        	if (ch != '0')
        	                {
                          	exit(0);
        	                }
        	                else
        	                {
                        	login n;
                           	}
                        }
                            }
                        }
                        else
                        {
                            obj_Set_Paper();
                        }

                	}
                	else if(choice2==2)
                	{
                        if(s_attendexam==1)
                        {
                            cout<<"OOPS... The exam have aldready started";
                            cout<<endl;
                            cout<<"YOU cannot change the questions";
                            cout<<endl;
                            Thank();

        	                while (true)
                                {
    	              if (_kbhit())
    	               {
                      	char ch = _getch();
                        	if (ch != '0')
        	                {
                          	exit(0);
        	                }
        	                else
        	                {
                        	login n;
                           	}
                       }

                	           }
                        }
                        else
                    	{
                    	    sub_Set_Paper();
                    	}
                	}
                	else
                	{
                	cout<<"INVALID CHOICE";
                	goto finale;
                	}

                	break;
            	case 2:
                	cout<<"\n1. Objective exam\n2. Subjective exam";
                	cout<<"\nEnter your choice:  ";
                	cin>>choice2;
                	if(choice2==1)
                	{
                    	if(o_attendexam==1)
                    	    obj_Correct_Paper();
                        else
                        {
                            cout<<"\nStudent has not attended the Exam yet!! Please Try again later";
                            cout<<endl;
                            Thank();
                            while (true) {
    	              if (_kbhit())
    	               {
                      	char ch = _getch();
                        	if (ch != '0')
        	                {
                          	exit(0);
        	                }
        	                else
        	                {
                        	login n;
                           	}

                        }
                	                    }
                        }
                	}
                	else if(choice2==2)
                	{
                    	if(s_attendexam==1)
                    	    sub_Correct_Paper();
                        else
                        {
                            cout<<"\nStudent has not attended the Exam yet!! Please Try again later";
                            cout<<endl;
                            Thank();
        	                while (true) {
    	              if (_kbhit())
    	               {
                      	char ch = _getch();
                        	if (ch != '0')
        	                {
                          	exit(0);
        	                }
        	                else
        	                {
                        	login n;
                           	}

                        }
                	                     }
                        }
                	}
                	else
                	{
                	cout<<"INVALID CHOICE";
                	goto finale;
                	}
                	break;
            	default:
                	cout<<"INVALID CHOICE";
                	goto finale;
            	}
            	finale:
                    endup();
                	return;
     	}
     	void verify_admin()
     	{
         	ifstream pointer_obj("obj_status.txt");
         	ifstream pointer_subj("subj_status.txt");
         	label:
         	{
            string temp;
         	cout<<"\n\nENTER\n '1' For Viewing Objective Exam Status\n '2' For Viewing Subjective Exam Status      ";
         	cin>>choice1;
         	switch(choice1)
         	{
         	case 1:
         	    obj_details();
         	    cout<<endl;
            	pointer_obj>>stat;
            	temp=(stat==1)?"Done":"Not Done";
            	cout<<"1. Question taking status	:"<<temp;
            	cout<<endl;
            	pointer_obj>>stat;
            	temp=(stat==1)?"Done":"Not Done";
            	cout<<"2. Answer writing status 	:"<<temp;
            	cout<<endl;
            	pointer_obj>>stat;
            	temp=(stat==1)?"Done":"Not Done";
            	cout<<"3. Paper correcting status   :"<<temp;
            	cout<<endl;
            	pointer_obj>>stat;
            	temp=(stat==1)?"Done":"Not Done";
            	cout<<"4. Mark viewing status   	:"<<temp;
            	cout<<endl;
            	cout<<"Enter 1 if you want to reboot this any other keys to continue  ";
            	cin>>change;
            	if(change==1)
                {
                   o_setpaper=0;
                   o_attendexam=0;
                   o_correctpaper=0;
                   o_viewresult=0;
                   cout<<"\nTHE OBJECTIVE EXAMINATION SYSTEM HAVE BEEN REBOOTED........";
                   cout<<endl;
                   cout<<"TRY AGAIN LATER...";
                   pointer_subj.close();
                   pointer_obj.close();
                   endup();
                   exit(0);
                }
                else
                    {
                    pointer_subj.close();
                    pointer_obj.close();
                    while (true)
                    {
    	              if (_kbhit())
    	               {
                      	char ch = _getch();
                        	if (ch != '0')
        	                {
                          	exit(0);
        	                }
        	                else
        	                {
                        	login n;
                           	}
                       }
                    }
                    }
            	break;
         	case 2:
         	    subj_details();
         	    cout<<endl;
            	pointer_subj>>stat;
            	temp=(stat==1)?"Done":"Not Done";
            	cout<<"1. Question taking status	:"<<temp;
            	cout<<endl;
            	pointer_subj>>stat;
            	temp=(stat==1)?"Done":"Not Done";
            	cout<<"2. Answer writing status 	:"<<temp;
            	cout<<endl;
            	pointer_subj>>stat;
            	temp=(stat==1)?"Done":"Not Done";
            	cout<<"3. Paper correcting status   :"<<temp;
            	cout<<endl;
            	pointer_subj>>stat;
            	temp=(stat==1)?"Done":"Not Done";
            	cout<<"4. Mark viewing status   	:"<<temp;
            	cout<<endl;
            	cout<<"Enter 1 if you want to reboot this any other keys to continue  ";
            	cin>>change;
            	if(change==1)
                {
                     s_setpaper=0;
                     s_attendexam=0;
                     s_correctpaper=0;
                     s_viewresult=0;
                cout<<"\nTHE SUBJECTIVE EXAMINATION SYSTEM HAVE BEEN REBOOTED........";
                cout<<endl;
                cout<<"TRY AGAIN LATER...";
                pointer_subj.close();
                pointer_obj.close();
                endup();
                exit(0);
                }
                else
                {
                pointer_subj.close();
                pointer_obj.close();
                Thank();
                    while (true) {
    	              if (_kbhit())
    	               {
                      	char ch = _getch();
                        	if (ch != '0')
        	                {
                          	exit(0);
        	                }
        	                else
        	                {
                        	login n;
                           	}
                       }
                }}
                break;
         	default:
            	cout<<"Invalid choice TRY again...";
            	goto label;
         	}
         	}

     	}
};

//MAIN
int main()
{

exam *exam_object;
char decision;
objective  obj_object;
subjective subj_object;
exam_object=&obj_object;
exam_object->Start_Program();
exam_object=&subj_object;
exam_object->startup();
login o;
  	while (true) {
    	if (_kbhit()) {
        	char ch = _getch();
        	if (ch != '0')
        	{
           	exit(0);
        	}
        	else
        	{
           	login n;
        	}
    	}
	}
	exam_object->endup();
	return 0;
}
