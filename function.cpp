#include <iostream>
#include <fstream>
#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <chrono>
#include <ctime>
#include "function.h"
using namespace std;

int User(void)
{
    cout << "1.Admin" << endl << "2.Patient" << endl << "3.Visitor" << endl;
    int digit;
    cout << "Select user type --->";
    cin >> digit;
    return digit;
}

//for sign up
bool Password(string password)
{
    int count1 = 0;
    int count2 = 0;
    int count3 = 0;
    int count = password.length();
    for(int i = 0; i < count; i++)
        if((int)password[i] >= 48 && (int)password[i] <= 57)
            count1++;

    for(int i = 0; i < count; i++)
        if((int)password[i] >= 65 && (int)password[i] <= 90)
            count2++;

    for(int i = 0; i < count; i++)
        if((int)password[i] >= 97 && (int)password[i] <= 122)
            count3++;

    if(count < 8 || count1 == 0 || count2 == 0 || count3 == 0)
        return false;
    return true;
}

string Tolower(string word)
{
    for(int i = 0; i < word.length(); i++)
    {
        word[i] = tolower(word[i]);
    }
    return word;
}

string Toupper(string word)
{
    for(int i = 0; i < word.length(); i++)
    {
        word[i] = toupper(word[i]);
    }
    return word; 
}

bool Review_signUp(string username)
{
    struct person p;
    ifstream infile("users.txt", ios::in);
    if(!infile)
    {
        cout << "file could not opened" << endl;
        exit(1);
    }

    string line;
    while(getline(infile, line))
    {
        if(line.find("username:") != string::npos)
        {
            int start = line.find("username:") + 9;
            int end = line.find("\t", start);
            p.username = line.substr(start, end - start);
        }        
        if(Tolower(p.username) == Tolower(username))
            return true; 
    }
    infile.close();
    return false;
}

//for login
bool Review_password(string password)
{
    struct person p;
    ifstream infile("users.txt", ios::in);
    if(!infile)
    {
        cout << "file could not opened" << endl;
        exit(1);
    }

    string line;
    while(getline(infile, line))
    {
        if(line.find("password:") != string::npos)
        {
            int start = line.find("password:") + 9;
            int end = line.find("\t",  start);
            p.password = line.substr(start, end - start);
        }
        
        if(p.password == password)
        {
            cout << "Login successful" << endl;
            return true;
        }
    }
    infile.close();
    return false;
}

void Make_file_patient(string username)
{
    string namefile = username + ".txt";
    ofstream outfile(namefile, ios::out | ios::app);
    if(!outfile)
    {
        cout << "file could not opened" << endl;
        exit(1);
    }
    outfile.close();
}

void Make_file_admin(string username, string password, string typeUser)
{
    ofstream outfile("admin.txt", ios::out | ios::app);
    if(!outfile)
    {
        cout << "file could not opened" << endl;
        exit(1);
    }
    outfile << "username:" << username << '\t' << "password:" << password << '\t' << "typeuser:" << typeUser << endl;
    outfile.close();
}

void Make_file_visitor(string username, string password, string typeUser)
{
    ofstream outfile("visitor.txt", ios::out | ios::app);
    if(!outfile)
    {
        cout << "file could not opened" << endl;
        exit(1);
    }
    outfile << "username:" << username << '\t' << "password:" << password << '\t' << "typeuser:" << typeUser << endl;
    outfile.close();
}

void Make_file_hospitalization(string username, long long int national_number)
{
    ofstream outfile("hospitalization.txt", ios::out | ios::app);
    if(!outfile)
    {
        cout << "file could not opened" << endl;
        exit(1);
    }
   outfile << endl << "username:" << username << '\t' << "nationalnumber:" << national_number;
    outfile.close();
}

void Make_file_discharge(string username, long long int national_number)
{
    ofstream outfile("discharge.txt", ios::out | ios::app);
    if(!outfile)
    {
        cout << "file could not opened" << endl;
        exit(1);
    }
    outfile << endl << "username:" << username << '\t' << "nationalnumber:" << national_number;
    outfile.close();
}

void Login(void)
{
    string password;
    cout << "Enter your password --->";
    cin >> password;
    bool result = Review_password(password);
    if(!result)
    {
        do
        {
            cout << "Password is wrong" << endl;
            cout << "Try again --->";
            cin >> password;
            result = Review_password(password);
        }while(!result);
    }
}

void Login_information_patient(string namefile)
{
    patien_information p;

    cout << "Enter Symptoms and Prescription_Drugs -->" << endl;
    cin >> p.symptoms >> p.prescription_drugs;

    ifstream infile(namefile);
    if(!infile)
    {
        cout << "File could not be opened!" << endl;
        exit(1);
    }

    string line;
    string newContent = "";

    while(getline(infile, line))
    {
        
        if(line.find("symptoms:") != string::npos)
        {
            int start = line.find("symptoms:") + 9;
            int end = line.find("\t", start);
            if(end != string::npos)
                line.replace(start, end - start, p.symptoms);
            else
                line.replace(start, line.length() - start, p.symptoms);
        }

        
        if(line.find("prescriptiondrugs:") != string::npos)
        {
            int start = line.find("prescriptiondrugs:") + 18;
            line.replace(start, line.length() - start, p.prescription_drugs);
        }

        newContent += line + "\n";
    }

    infile.close();

    ofstream outfile(namefile);
    if(!outfile)
    {
        cout << "File could not be opened!" << endl;
        exit(1);
    }

    outfile << newContent;
    outfile.close();
}

string SignUp_login(int type_user)
{  
    ofstream ofile("users.txt", ios::out | ios::app);
    ofile.close();
    struct person p;
    cout << "Enter usernmae --->";
    cin >> p.username;
    string namefile = p.username + ".txt";
    bool result = Review_signUp(p.username);
    if(result)
    {
        // login
        Login();
        Login_information_patient(namefile);
    }
    else
    {
        // sign up
        cout << "Enter password --->";
        cin >> p.password;
        bool result1 = Password(p.password);
        while(!result1)
        {
            cout << "invalid" << endl;
            cout << "Try again --->" << endl;
            cout << "Enter password --->" << endl;
            cin >> p.password;
            result1 = Password(p.password);
        }
        
        if(type_user == 1)
        {
            p.type_user = "Admin";
            Make_file_admin(p.username, p.password, p.type_user);
        }
        else if(type_user == 2)
        {
            p.type_user = "Patient";
            Make_file_patient(p.username);
        }
        else if(type_user == 3)
        {
            p.type_user = "Visitor";
            Make_file_visitor(p.username, p.password, p.type_user);
        }

        ofstream outfile("users.txt", ios::out | ios::app);
        if(!outfile)
        {
            cout << "file could not opened" << endl;
            exit(1);
        }
        outfile << "username:" << p.username << '\t' << "password:" << p.password << '\t' << "typeuser:" << p.type_user << endl;
        outfile.close();
    }
    return namefile;
}

long long int Enter_information_patient(string namefile)
{
    struct patien_information p;
    cout << "Enter Gender, Age, Weight, Height, National_number, Symptoms and Prescription_Drugs -->" << endl;
    cin >> p.gender >> p.age >> p.weight >> p.height >> p.national_number >> p.symptoms >> p. prescription_drugs;
    ofstream outfile(namefile, ios::out | ios::app);
    if(!outfile)
    {
        cout << "file could not opened" << endl;
        exit(1);
    }

    outfile << "gender:" << p.gender << '\t' << "age:" << p.age << '\t' << "weight:" << p.weight 
    << '\t' << "height:" << p.height << '\t' << "nationalnumber:" << p.national_number << endl
    << "symptoms:" << p.symptoms << '\t' << "prescriptiondrugs:" << p.prescription_drugs;
    outfile.close();
    return p.national_number;
}

bool Emergency(string namefile)
{
    struct patien_information p;
    ifstream infile(namefile, ios::in);
    if(!infile)
    {
        cout << "file could not opened" << endl;
        exit(1);
    }
    string symptoms1 = "severebleeding";
    string symptoms2 = "palpitation";
    string symptoms3 = "traumaticbraininjury";
    string symptoms4 = "amputation";
    string symptoms5 = "thermalburn";
    string symptoms6 = "asphyxiaanddyspnea";  
    string symptoms7 = "myocardialinfarction";
    string symptoms8 = "severeinjuriesfromanaccident";
    string line;
    while(getline(infile, line))
    {
        if(line.find("symptoms:") != string::npos)
        {
            int start = line.find("symptoms:") + 9;
            int end = line.find("\t", start);
            p.symptoms = line.substr(start, end - start);
        }
    
        string symptoms = Tolower(p.symptoms);        
        if(symptoms == symptoms1 || symptoms == symptoms2 || symptoms == symptoms3 || symptoms == symptoms4 
        ||symptoms == symptoms5 || symptoms == symptoms6 || symptoms == symptoms7 || symptoms == symptoms8)
            return true;
    }
    infile.close();
    return false;
}

bool Children(string namefile)
{
    struct patien_information p;
    ifstream infile(namefile, ios::in);
    if(!infile)
    {
        cout << "file could not opened" << endl;
        exit(1);
    }

    string line;
    while(getline(infile, line))
    {
        if(line.find("age:") != string::npos)
        {
            int start = line.find("age:") + 4;
            int end = line.find("\t", start);
            p.age = stoi(line.substr(start, end - start));
        }
    
        if(p.age < 18)
            return true;
    }
    infile.close();
    return false;
}

bool Nerves(string namefile)
{
    struct patien_information p;
    ifstream infile(namefile, ios::in);
    if(!infile)
    {
        cout << "file could not opened" << endl;
        exit(1);
    }
    string line;
    while(getline(infile, line))
    {
        if(line.find("symptoms:") != string::npos)
        {
            int start = line.find("symptoms:") + 9;
            int end = line.find("\t", start);
            p.symptoms = line.substr(start, end - start);
        }
        string symptoms = Tolower(p.symptoms);
        if(symptoms == "stress" || symptoms ==  "anxiety")
            return true;
    }
    return false;
    infile.close();
}

void Blood_pressure(string namefile)
{
    struct patien_information p;
    cout << "Enter your daily salt intake --->" << endl;
    cout << "1.rarely(0 mg)" << endl << "2.sometimes(2 mg)" << endl << "3.a lot(5 mg)" << endl;
    cout << "Enter a digit --->";
    int option;
    cin >> option;
    int amount;
    switch(option)
    {
        case 1:
            amount = 0;
            break;
        case 2:
            amount = 2;
            break;
        case 3:
            amount = 5;
            break;
    }

    ifstream infile(namefile, ios::in);
    if(!infile)
    {
        cout << "file could not opened!" << endl;
        exit(1); 
    }
    string line;
    while(getline(infile, line))
    {
        if(line.find("weight:") != string::npos)
        {
            int start = line.find("weight:") + 7;
            int end = line.find("\t", start);
            p.weight = stof(line.substr(start, end - start));
        } 
    }
    infile.close();
    float SBP = 40 + p.weight + amount;
    cout << "SBP:" << SBP << endl; 
    
    ofstream outfile(namefile, ios::out | ios::app);
    if(!outfile)
    {
        cout << "file could not opened" << endl;
        exit(1);
    }
    outfile << endl << "SBP:" << SBP;
    outfile.close();
}

void Drug_interaction(string namefile)
{
    bool test = false;
    struct patien_information p;
    cout << "Do you take painkillers?(Yes or No)" << endl;
    string answer;
    cout << "Enter --->";
    cin >> answer;
    if(Tolower(answer) == "yes")
    {
        ifstream infile(namefile, ios::in);
        if(!infile)
        {
            cout << "file could not opened!" << endl;
            exit(1);
        }
        string line;
        while(getline(infile, line))
        {
            if(line.find("prescriptiondrugs:") != string::npos)
            {
                int start = line.find("prescriptiondrugs:") + 18;
                int end = line.find("\t", start);
                p.prescription_drugs = line.substr(start, end - start);
                if(Tolower(p.prescription_drugs) == "warfarin")
                {
                    infile.close();
                    test = true;
                    break;
                }
            }       
        }
        if(test)
        {
            ofstream outfile(namefile, ios::out | ios::app);
            if(!outfile)
            {
                cout << "file could not opened!" << endl;
                exit(1);
            }
            outfile << endl << "Drug interaction was observed";
            outfile.close();
        }
    }
}

void Blood_group(string namefile)
{
    cout << "Enter your father's blood type --->";
    string dad_blood;
    cin >> dad_blood;
    cout << "Enter your mother's blood type --->";
    string mom_blood;
    cin >> mom_blood;
    cout << "Enter your father's Rh --->";
    string Rh_dad;
    cin >> Rh_dad;
    cout << "Enter your mather's Rh --->";
    string Rh_mom;
    cin >> Rh_mom;
    
    //blood type
    string child_blood;
    if(Tolower(dad_blood) == "ab" && Tolower(mom_blood) == "ab")
        child_blood = "AB";
    else if(Tolower(dad_blood) == "ab" || Tolower(mom_blood) == "ab")
    {
        srand(time(0));
        int turn = rand() % 3;
        switch(turn)
        {
            case 0:
                child_blood = "A";
                break;
            case 1:
                child_blood = "B";
                break;
            case 2:
                child_blood = "AB";
                break;
        }
    }
    else if(Tolower(dad_blood) == "o" && Tolower(mom_blood) == "o")
        child_blood = "O";
    else if(Tolower(dad_blood) == "o")
        child_blood = Toupper(mom_blood);
    else if(Tolower(mom_blood) == "o")
        child_blood = Toupper(dad_blood);
    else if(Tolower(dad_blood) == "a" && Tolower(mom_blood) == "a")
        child_blood = "A";
    else if(Tolower(dad_blood) == "a" || Tolower(mom_blood) == "a")
    {
        srand(time(0));
        int turn = rand() % 2;
        switch(turn)
        {
            case 0:
                child_blood = "A";
                break;
             case 1:
                child_blood = "B";
                break;
        }
    }
    else if(Tolower(dad_blood) == "b" && Tolower(mom_blood) == "b")
        child_blood = "B";
    else if(Tolower(dad_blood) == "b" || Tolower(mom_blood) == "b")
    {
        srand(time(0));
        int turn = rand() % 2;
        switch(turn)
        {
            case 0:
                child_blood = "A";
                break;
             case 1:
                child_blood = "B";
                break;
        }
    }

    // Rh
    string Rh_child;
    if(Tolower(Rh_dad) == "negative" && Tolower(Rh_dad) == "negative")
        Rh_child = "-";
    else
    {
        srand(time(0));
        int turn = rand() % 2;
        switch(turn)
        {
            case 0:
                Rh_child = "+";
                break;
            case 1:
                Rh_child = "-";
                break;
        }
    }
    
    ofstream outfile(namefile, ios::out | ios::app);
    if(!outfile)
    {
        cout << "file could not opened!" << endl;
        exit(1);
    }
    
    string child_blood_group = Rh_child + child_blood;
    cout << "Blood Type:" << child_blood_group << endl;
    outfile << endl << "Blood Type:" << child_blood_group;
    outfile.close();
}

void EVM(string namefile)
{
    srand(time(0));
    int E = rand() % 5 + 1;
    int V = rand() % 5 + 1;
    int M = rand() % 5 + 1;

    ofstream outfile(namefile, ios::out | ios::app);
    if(!outfile)
    {
        cout << "file could not opened!" << endl;
        exit(1);
    }
    outfile << endl << "EyeResponse:" << E << '\t' << "VerbalResponse:" << V << '\t' << "MotorResponse:" << M;
    outfile.close();
}

int Level_consciousness(string namefile)
{
    ifstream infile(namefile, ios::in);
    if(!infile)
    {
        cout << "file could not opened!" << endl;
        exit(1);
    }
    string line;
    int E = 0;
    int V = 0; 
    int M = 0;
    while(getline(infile, line))
    {
        if(line.find("EyeResponse:") != string::npos)
        {
            int start = line.find("EyeResponse:") + 12;
            if(line.find("\t", start) != string::npos)
            {
                int end = line.find("\t", start);
                E = stoi(line.substr(start, end - start));
            }
        }
        
        if(line.find("VerbalResponse:") != string::npos)
        {
            int start = line.find("VerbalResponse:") + 15;
            if(line.find("\t", start) != string::npos)
            {
                int end = line.find("\t", start);
                V = stoi(line.substr(start, end - start));
            }
        }

        if(line.find("MotorResponse:") != string::npos)
        {
            int start = line.find("MotorResponse:") + 14;
            int end = line.find("\t", start);

            if(end != string::npos)
                M = stoi(line.substr(start, end - start));
            else
                M = stoi(line.substr(start));
        }
    }
    infile.close();

    int GCS = E + V + M;
    ofstream outfile(namefile, ios::out | ios::app);
    if(!outfile)
    {
        cout << "file could not opened!" << endl;
        exit(1);
    }
    if(GCS >= 3 && GCS <= 8)
    {
        cout << "GCS = " << GCS << endl << "Possible coma, the patient's condition is critical" << endl;
        outfile << endl << "GCS:" << GCS << '\t' << "Possible coma, the patient's condition is critical";
    }
    else if(GCS >= 9 && GCS <= 12)
    {
        cout << "GCS = " << GCS << endl << "Moderate injury, the patient requires medical care" << endl;
        outfile << endl << "GCS:" << GCS << '\t' << " Moderate injury; the patient requires medical care";
    }
    else if(GCS >= 13 && GCS <= 15)
    {
        cout << "GCS = " << GCS << endl << "Good level of consciousness; the patient's condition is stable" << endl;
        outfile << endl << "GCS:" << GCS << '\t' << "Good level of consciousness; the patient's condition is stable";
    }
    outfile.close();
    return GCS;
}

void BMI(string namefile)
{
    struct patien_information p;
    ifstream infile(namefile, ios::in);
    if(!infile)
    {
        cout << "File could not opened!" << endl;
        exit(1);
    }
    string line;
    while(getline(infile, line))
    {   
        if(line.find("weight:") != string::npos)
        { 
            int start = line.find("weight:") + 7;
            int end = line.find("\t", start);
            p.weight = stof(line.substr(start, end - start));
        }

        if(line.find("height:") != string::npos)
        {
            int start = line.find("height:") + 7;
            int end = line.find("\t", start);
            p.height = stof(line.substr(start, end - start));
        }
    }
    float BMI = p.weight / (pow(p.height, 2));
    infile.close();

    ofstream outfile(namefile, ios::out | ios::app);
    if(!outfile)
    {
        cout << "File could not opened!" << endl;
        exit(1);
    }
    outfile << endl << "BMI:" << BMI;
    outfile.close();
    cout << "BMI = " << BMI << endl;
}

void Anxiety(string namefile)
{
    int q1 = 0;
    int q2 = 0;
    int q3 = 0;
    cout << "Using numberical score (faom 1 to 4), indicate how much the question in each section correspond to your mental state." << endl;
    cout << "You must answer all the question!" << endl;

    cout << "Anxiety Part" << endl;
    cout << "1.I worry excessively about everyday matters." << endl;
    cout << "Enter your score ---->";
    cin >> q1;
    while (q1 < 1 || q1 > 4)
    {
        cout << "Score is wrong!" << endl;
        cout << "Enter your score ---->";
        cin >> q1;
    }
    
    cout << "2.It matters a lot to me if someone is upset with me." << endl;
    cout << "Enter your score ---->";
    cin >> q2;
    while (q2 < 1 || q2 > 4)
    {
        cout << "Score is wrong!" << endl;
        cout << "Enter your score ---->";
        cin >> q2;
    }

    cout << "3.I feel anxious when talking to strangers." << endl;
    cout << "Enter your score ---->";
    cin >> q3;
    while (q3 < 1 || q3 > 4)
    {
        cout << "Score is wrong!" << endl;
        cout << "Enter your score ---->";
        cin >> q3;
    }

    int final_score = (q1 + q2 + q3) * 3;
    ofstream outfile(namefile, ios::out | ios::app);
    if(!outfile)
    {
        cout << "File could not opened!" << endl;
        exit(1);
    }
    if(final_score >= 9 && final_score <= 18)
    {
        cout << "Your Anxiety Level is Low." << endl;
        outfile << endl << "Anxiety Level is Low";
        outfile.close();
    }
    else if(final_score >= 21 && final_score <= 27)
    {
        cout << "Your Anxiety Level is Medium." << endl;
        outfile << endl << "Anxiety Level is Medium";
        outfile.close();
    }
    else if(final_score >= 30 && final_score <= 36)
    {
        cout << "Your Anxiety Level is High." << endl;
        outfile << endl << "Anxiety Level is High";
        outfile.close();
    }
}

void Depression(string namefile)
{
    int q1 = 0;
    int q2 = 0;
    int q3 = 0;
    int q4 = 0;
    cout << " Depression Part" << endl;
    cout << "1.I feel guilt or worthlessness." << endl;
    cout << "Enter your score ---->";
    cin >> q1;
    while (q1 < 1 || q1 > 4)
    {
        cout << "Score is wrong!" << endl;
        cout << "Enter your score ---->";
        cin >> q1;
    }
    
    cout << "2.I am often sad or depressed." << endl;
    cout << "Enter your score ---->";
    cin >> q2;
    while (q2 < 1 || q2 > 4)
    {
        cout << "Score is wrong!" << endl;
        cout << "Enter your score ---->";
        cin >> q2;
    }

    cout << "3.I feel hopeless or uncertain about the future." << endl;
    cout << "Enter your score ---->";
    cin >> q3;
    while (q3 < 1 || q3 > 4)
    {
        cout << "Score is wrong!" << endl;
        cout << "Enter your score ---->";
        cin >> q3;
    }
    
    cout << "4.I blame myself excessively." << endl;
    cout << "Enter your score ---->";
    cin >> q4;
    while (q4 < 1 || q4 > 4)
    {
        cout << "Score is wrong!" << endl;
        cout << "Enter your score ---->";
        cin >> q4;
    }

    int final_score = (q1 + q2 + q3 + q4) * 4;
    ofstream outfile(namefile, ios::out | ios::app);
    if(!outfile)
    {
        cout << "File could not opened!" << endl;
        exit(1);
    }
    if(final_score >= 16 && final_score <= 32)
    {
        cout << "Your  Depression Level is Low." << endl;
        outfile << endl << " Depression Level is Low";
        outfile.close();
    }
    else if(final_score >= 36 && final_score <= 48)
    {
        cout << "Your  Depression Level is Medium." << endl;
        outfile << endl << " Depression Level is Medium";
        outfile.close();
    }
    else if(final_score >= 52 && final_score <= 64)
    {
        cout << "Your  Depression Level is High." << endl;
        outfile << endl << " Depression Level is High";
        outfile.close();
    }
}

void Stress(string namefile)
{
    int q1 = 0;
    int q2 = 0;
    
    cout << "Stress Part" << endl;
    cout << "1.In difficult situations, I feel like I am losing control." << endl;
    cout << "Enter your score ---->";
    cin >> q1;
    while (q1 < 1 || q1 > 4)
    {
        cout << "Score is wrong!" << endl;
        cout << "Enter your score ---->";
        cin >> q1;
    }
    
    cout << "2.I cannot easily distance myself from stressful thoughts." << endl;
    cout << "Enter your score ---->";
    cin >> q2;
    while (q2 < 1 || q2 > 4)
    {
        cout << "Score is wrong!" << endl;
        cout << "Enter your score ---->";
        cin >> q2;
    }

    int final_score = (q1 + q2) * 2;
    ofstream outfile(namefile, ios::out | ios::app);
    if(!outfile)
    {
        cout << "File could not opened!" << endl;
        exit(1);
    }
    if(final_score >= 4 && final_score <= 8)
    {
        cout << "Your Stress Level is Low." << endl;
        outfile << endl << "Stress Level is Low";
        outfile.close();
    }
    else if(final_score >= 10 && final_score <= 12)
    {
        cout << "Your Stress Level is Medium." << endl;
        outfile << endl << "Stress Level is Medium";
        outfile.close();
    }
    else if(final_score >= 14 && final_score <= 16)
    {
        cout << "Your Stress Level is High." << endl;
        outfile << endl << "Stress Level is High";
        outfile.close();
    }
}

int To_refer(void)
{
    struct patien_information p;
    long long int nationalnumber;
    bool result = false;
    int type_user = User();
    string namefile = SignUp_login(type_user);
    string filename = namefile;
    int GCS;
    if(type_user != 2)
        return type_user;
    else 
        nationalnumber = Enter_information_patient(namefile);
    bool emergency = Emergency(namefile);
    if(emergency)
    {
        EVM(namefile);
        Blood_pressure(namefile);
        Drug_interaction(namefile);
        Blood_group(namefile);
        GCS = Level_consciousness(namefile);
        string line;
        ifstream infile(namefile, ios::in);
        if(!infile)
        {
            cout << "File could not opened!" << endl;
            exit(1);
        }
        while(getline(infile, line))
        {
            if(line.find("symptoms:") != string::npos)
            {
                 int start = line.find("symptoms:") + 9;
                int end = line.find("\t", start);
                p.symptoms = line.substr(start, end - start);
                p.symptoms = Tolower(p.symptoms);
                if(p.symptoms == "severebleeding" || p.symptoms == "traumaticbraininjury" || p.symptoms == "amputation" 
                || p.symptoms == "asphyxiaanddyspnea" ||p.symptoms =="severeinjuriesfrom an accident")
                result = true;
            } 
        }
        infile.close();

        string username = namefile.erase(namefile.rfind("."));
        if(result || GCS < 13)
            Make_file_hospitalization(username, nationalnumber);
        else
            Make_file_discharge(username, nationalnumber);
    }
    
    bool nerves = Nerves(filename);
    if(nerves)
    {
        Anxiety(filename);
        cout << endl << endl;
        Depression(filename);
        cout << endl << endl;
        Stress(filename);
    }

    bool children = Children(filename);
    if(children)
        BMI(filename);
}

int Visit(void)
{
    auto now = std::chrono::system_clock::now();
    time_t current_time = std::chrono::system_clock::to_time_t(now);
    tm *local_time = localtime(&current_time);
    int hour = local_time->tm_hour;

    if(hour >= 9 && hour <= 18)
   {
        bool test = false;
        cout << "Enter your patient's username --->";
        string username;
        cin >> username;
        
        ifstream infile("hospitalization.txt", ios::in);
        if(!infile)
        {
            cout << "File could not opened!" << endl;
            exit(1);
        }
        string line;
        string name;
        while(getline(infile, line))
        {
            if(line.find("username:") != string::npos)
            {
                int start = line.find("username:") + 9;
                int end = line.find("\t", start);
                name = line.substr(start, end - start);
            }
            
            if(Tolower(name) == Tolower(username))
            {
                cout << "Meetimg is allowed." << endl;
                test = true;
                return 0;
            }
        }
        if(!test)
        {
            ifstream infile("discharge.txt", ios::in);
            if(!infile)
            {
                cout << "File could not opened!" << endl;
                exit(1);
            }
            while(getline(infile, line))
            {
                if(line.find("username:") != string::npos)
                {
                    int start = line.find("username:") + 9;
                    int end = line.find("\t", start);
                    name = line.substr(start, end - start);
                }

                if(Tolower(name) == Tolower(username))
                {
                    cout << "the patient has been discharged!" << endl;
                    cout << "Meeting is not allowed!" << endl;
                    return 1;
                }
            }
        }  
    }
    else
    {
        cout << "Meeting time has ended!" << endl;
        return 1;
    }
}

void Print(string namefile)
{
    ifstream infile(namefile, ios::in);
    if(!infile)
    {
        cout << "File could not opened!" << endl;
        exit(1);
    }
    string line;
    while(getline(infile, line))
    {
        cout << line << endl;
    }
    infile.close();
}

void Add(string namefile)
{
    string username;
    long long int id;
    cout << "Enter patient username --->";
    cin >> username;
    cout << "Enter patient national number --->";
    cin >> id;

    ofstream outfile(namefile, ios::out | ios::app);
    if(!outfile)
    {
        cout << "File could not opened!" << endl;
        exit(1);
    }
    outfile << endl << "username:" << username << '\t' << "nationalnumber:" << id;
    outfile.close();
}

void Admin(void)
{
    while(1)
    {
        cout << "1.View admitted patients" << endl << "2.View discharged patients" << endl <<
        "3.Add to admitted list" << endl << "4.Add to discharged list" << endl << "5.Quit" << endl;
        int digit;
        cout << "Eter option digit --->";
        cin >> digit;

        switch(digit)
        {
            case 1:
                Print("hospitalization.txt");
                break;
            case 2:
                Print("discharge.txt"); 
                break;
            case 3:
                Add("hospitalization.txt");
                break;
            case 4:
                Add("discharge.txt");
                break;
        }
        if(digit == 5)
            break;
    }
}

void All_processes(void)
{
    int user_type = To_refer();
    switch(user_type)
    {
        case 1:
            Admin();
            break;
        case 3:
            Visit();
            break;
    }
}