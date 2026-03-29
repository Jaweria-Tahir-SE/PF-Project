#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <thread>
#include <chrono>
using namespace std;

const int BUS_COUNT = 5;
const int CITY_COUNT = 25;

// ================= GLOBAL DATA =================
string names[100], addresses[100], mobiles[100], emails[100], passwords[100];
int userCount = 0;

int seats[BUS_COUNT][10];
int busFrom[BUS_COUNT], busTo[BUS_COUNT];

string cities[CITY_COUNT] = {
 "Islamabad","Rawalpindi","Lahore","Karachi","Peshawar",
 "Quetta","Multan","Faisalabad","Sialkot","Gujranwala",
 "Bahawalpur","Sargodha","Sukkur","Hyderabad","Larkana",
 "Abbottabad","Mardan","Swat","Muzaffarabad","Mirpur",
 "Jhelum","Chakwal","Attock","Kasur","Okara"
};

string timings[5];
int fare[CITY_COUNT][CITY_COUNT];

// ================= UTILITY =================
void pauseMsg(string m){
    cout<<m<<endl;
    this_thread::sleep_for(chrono::milliseconds(800));
}

// ================= FILE HANDLING =================
void loadUsers(){
    ifstream f("users.txt");
    if(!f) return;
    while(getline(f,names[userCount],'|')){
        getline(f,addresses[userCount],'|');
        getline(f,mobiles[userCount],'|');
        getline(f,emails[userCount],'|');
        getline(f,passwords[userCount]);
        userCount++;
    }
    f.close();
}

void saveUser(int i){
    ofstream f("users.txt",ios::app);
    f<<names[i]<<"|"<<addresses[i]<<"|"<<mobiles[i]<<"|"
     <<emails[i]<<"|"<<passwords[i]<<endl;
    f.close();
}

// ================= SEATS FILE =================
void loadSeats(){
    ifstream f("seats.txt");
    if(!f) return;
    for(int i=0;i<BUS_COUNT;i++)
        for(int j=0;j<10;j++)
            f>>seats[i][j];
    f.close();
}

void saveSeats(){
    ofstream f("seats.txt");
    for(int i=0;i<BUS_COUNT;i++){
        for(int j=0;j<10;j++) f<<seats[i][j]<<" ";
        f<<endl;
    }
    f.close();
}

// ================= RANDOM =================
void genSeats(){
    for(int i=0;i<BUS_COUNT;i++)
        for(int j=0;j<10;j++)
            seats[i][j]=rand()%2;
}

void genTimings(){
    for(int i=0;i<5;i++){
        int h=6+rand()%12;
        int m=(rand()%4)*15;
        string ap=(h<12?" AM":" PM");
        if(h>12) h-=12;
        timings[i]=to_string(h)+":"+(m==0?"00":to_string(m))+ap;
    }
}

void genFares(){
    for(int i=0;i<CITY_COUNT;i++)
        for(int j=0;j<CITY_COUNT;j++)
            fare[i][j]=(i==j?0:600+rand()%3000);
}

void genAdminRoutes(){
    for(int i=0;i<BUS_COUNT;i++){
        do{
            busFrom[i]=rand()%CITY_COUNT;
            busTo[i]=rand()%CITY_COUNT;
        }while(busFrom[i]==busTo[i]);
    }
}

// ================= VALIDATION =================
bool validMobile(string m){
    if(m.length()!=11) return false;
    for(char c:m) if(c<'0'||c>'9') return false;
    return true;
}

bool validEmail(string e){
    for(char c:e) if(c=='@') return true;
    return false;
}

// ================= REGISTER =================
void registerUser(){
    cin.ignore();
    cout<<"\n--- REGISTER ---\n";
    cout<<"Name: "; getline(cin,names[userCount]);
    cout<<"Address: "; getline(cin,addresses[userCount]);

    do{
        cout<<"Mobile: "; getline(cin,mobiles[userCount]);
        if(!validMobile(mobiles[userCount])) cout<<"Invalid mobile\n";
    }while(!validMobile(mobiles[userCount]));

    do{
        cout<<"Email: "; getline(cin,emails[userCount]);
        if(!validEmail(emails[userCount])) cout<<"Invalid email\n";
    }while(!validEmail(emails[userCount]));

    cout<<"Password: "; cin>>passwords[userCount];
    saveUser(userCount);
    userCount++;
    cout<<"Account created successfully\n";
}

// ================= LOGIN =================
int login(){
    string n,p;
    cin.ignore();
    cout<<"Name: "; getline(cin,n);
    cout<<"Password: "; getline(cin,p);

    if(n=="admin" && p=="1234") return -1;

    for(int i=0;i<userCount;i++)
        if(names[i]==n && passwords[i]==p) return i;

    cout<<"Login failed\n";
    return -2;
}

// ================= SEATS DISPLAY =================
void showSeats(int b){
    for(int i=0;i<10;i++)
        cout<<"Seat "<<i+1<<": "<<(seats[b][i]?"Booked":"Free")<<" | ";
    cout<<endl;
}

// ================= PAYMENT SLIP =================
void generateSlip(string user,string method,int bus,int seat,
                  int f,int t,int ti,int amount){

    cout<<"\n==============================\n";
    cout<<"  SEAT BOOKED SUCCESSFULLY\n";
    cout<<"==============================\n";
    cout<<"Route: "<<cities[f]<<" -> "<<cities[t]<<endl;
    cout<<"Bus No: "<<bus+1<<endl;
    cout<<"Seat No: "<<seat<<endl;
    cout<<"Timing: "<<timings[ti]<<endl;
    cout<<"Payment Method: "<<method<<endl;
    cout<<"Amount Paid: Rs "<<amount<<endl;
    cout<<"==============================\n";

    ofstream r("receipt_"+user+".txt",ios::app);
    r<<"SEAT BOOKED SUCCESSFULLY\n";
    r<<"Route: "<<cities[f]<<" -> "<<cities[t]<<endl;
    r<<"Bus No: "<<bus+1<<endl;
    r<<"Seat No: "<<seat<<endl;
    r<<"Timing: "<<timings[ti]<<endl;
    r<<"Payment Method: "<<method<<endl;
    r<<"Amount Paid: Rs "<<amount<<endl;
    r<<"------------------------------\n";
    r.close();
}

// ================= USER PANEL =================
void userPanel(int idx){
    while(true){
        int ch;
        cout<<"\n1.Profile 2.Book Seat 3.History 4.Exit\nChoice: ";
        cin>>ch;

        if(ch==1){ // PROFILE DISPLAY
            cout<<"\n--- USER PROFILE ---\n";
            cout<<"Name: "<<names[idx]<<endl;
            cout<<"Address: "<<addresses[idx]<<endl;
            cout<<"Mobile: "<<mobiles[idx]<<endl;
            cout<<"Email: "<<emails[idx]<<endl;
        }

        else if(ch==2){
            for(int i=0;i<CITY_COUNT;i++)
                cout<<i+1<<" "<<cities[i]<<endl;

            int f,t;
            cout<<"From: "; cin>>f;
            cout<<"To: "; cin>>t;
            if(f<1||t<1||f>CITY_COUNT||t>CITY_COUNT||f==t) continue;

            genTimings();
            for(int i=0;i<5;i++) cout<<i+1<<" "<<timings[i]<<endl;
            int ti; cout<<"Timing: "; cin>>ti; ti--;

            int bus=rand()%BUS_COUNT;
            showSeats(bus);

            int s;
            do{
                cout<<"Seat (1-10): "; cin>>s;
            }while(s<1||s>10||seats[bus][s-1]);

            cout<<"\n1.EasyPaisa \n2.JazzCash \n3.Bank App\nChoice: ";
            int pm; cin>>pm;

            string method = (pm==1?"EasyPaisa":pm==2?"JazzCash":"Bank App");
            string acc,pass;
            cout<<"Mobile/Account No: "; cin>>acc;
            cout<<"Password: "; cin>>pass;

            cout<<"\n1.Pay 2.Exit\nChoice: ";
            int pay; cin>>pay;
            if(pay!=1) continue;

            pauseMsg("Processing payment...");
            seats[bus][s-1]=1;
            saveSeats();

            int amount=fare[f-1][t-1];

            ofstream h("history_"+names[idx]+".txt",ios::app);
            h<<"Route: "<<cities[f-1]<<" -> "<<cities[t-1]<<endl;
            h<<"Bus No: "<<bus+1<<endl;
            h<<"Seat No: "<<s<<endl;
            h<<"Timing: "<<timings[ti]<<endl;
            h<<"Amount Paid: Rs "<<amount<<endl;
            h<<"--------------------------------\n";
            h.close();

            generateSlip(names[idx],method,bus,s,f-1,t-1,ti,amount);
        }

        else if(ch==3){
            ifstream h("history_"+names[idx]+".txt");
            string line;
            while(getline(h,line)) cout<<line<<endl;
            h.close();
        }

        else if(ch==4) break;
    }
}

// ================= ADMIN PANEL =================
void adminPanel(){
    while(true){
        int ch;
        cout<<"\n1.View Buses 2.Exit\nChoice: ";
        cin>>ch;

        if(ch==1){
            for(int i=0;i<BUS_COUNT;i++){
                int c=0;
                for(int j=0;j<10;j++) if(seats[i][j]) c++;
                cout<<"Bus "<<i+1<<" "<<cities[busFrom[i]]
                    <<" -> "<<cities[busTo[i]]
                    <<" Passengers: "<<c<<endl;
            }
        }
        else break;
    }
}

// ================= MAIN =================
int main(){
    srand(time(0));
    loadUsers();
    genFares();
    genAdminRoutes();

    ifstream chk("seats.txt");
    if(!chk) genSeats();
    else loadSeats();

    cout<<"Welcome to Online Ride Booking System\n";

    while(true){
        int ch;
        cout<<"\n1.Register \n2.Login \n3.Exit\nChoice: ";
        cin>>ch;

        if(ch==1) registerUser();
        else if(ch==2){
            int r=login();
            if(r==-1) adminPanel();
            else if(r>=0) userPanel(r);
        }
        else break;
    }
    return 0;
}