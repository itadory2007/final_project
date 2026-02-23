#ifndef  function_h
#define function_h
#include <string>
using namespace std;

struct person{
    string username;
    string password;
    string type_user;
};

struct patien_information{
    string gender;
    int age;
    float weight;
    float height;
    long long int national_number;
    string symptoms;
    string prescription_drugs;
};

string Tolower(string word);
string Toupper(string word);
void Make_file_patient(string username);
void Make_file_hospitalization(string username, long long int national_number);
void Make_file_discharge(string username, long long int national_number);
void Make_file_admin(string username, string password, string typeUser);
void Make_file_visitor(string username, string password, string typeUser);
int User(void);
bool Password(string password);
bool Review_signUp(string username);
bool Review_password(string password);
void Login(void);
string SignUp_login(int type_user);
long long int Enter_information_patient(string namefile);
void Login_information_patient(string namefile);
bool Emergency(string namefile);
bool Children(string namefile);
bool Nerves(string namefile);
void Blood_pressure(string namefile);
void Drug_interaction(string namefile);
void Blood_group(string namefile);
void EVM(string namefile);
int Level_consciousness(string namefile);
void BMI(string namefile);
void Anxiety(string namefile);
void Depression(string namefile);
void Stress(string namefile);
int To_refer(void);
int Visit(void);
void Print(string namefile);
void Add(string namefile);
void Admin(void);
void All_processes(void);

#endif