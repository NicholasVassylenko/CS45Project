#ifndef ARRAY_H
#define ARRAY_H


#include <iostream>
#include <fstream>
#include <string>
using namespace std;


class Data{
    private:
    int newMax = 20;
    public:
    int count = 0;
    int *ID;
    double *GPA;
    string *Name;
        Data(){
            ID = new int[newMax];
            GPA = new double[newMax];
            Name = new string[newMax];
        }
        
    void fileTransfer(int input){
        ifstream F("file.txt");
            if(!F){
                cout << "Fail";
                return;
            }
  while (getline(F, Name[count])) {
        F >> GPA[count];
        F >> ID[count];
        F.ignore();
        count++;
        newSize(count);
    }
    if(input == 1){
    quicksort(0, count - 1);
    }
    else if(input == 2){
        Dquicksort(0, count - 1);
    }
    }
    void newSize(int &count){
        if(count >= newMax){
            newMax = newMax * 2;
            int *tempID = new int[newMax];
            string *tempName = new string[newMax];
            double *tempGPA = new double [newMax];
            for(int i = 0; i < count; i++){
                tempGPA[i] = GPA[i];
                tempID[i] = ID[i];
                tempName[i] = Name[i];
            }
            delete [] ID;
            delete [] GPA;
            delete [] Name;
            ID = new int[newMax];
            GPA = new double[newMax];
            Name = new string[newMax];
            ID = tempID;
            GPA = tempGPA;
            Name = tempName;
        }
    }
   void swapAll(int a, int b){
    string tempName = Name[a];
    double tempGPA = GPA[a];
    int tempID = ID[a];

    Name[a] = Name[b];
    GPA[a] = GPA[b];
    ID[a] = ID[b];

    Name[b] = tempName;
    GPA[b] = tempGPA;
    ID[b] = tempID;
}

int partition(int low, int high){
    string pivot = Name[high];
    int i = low - 1;

    for(int j = low; j < high; j++){
        if(Name[j] < pivot){
            i++;
            swapAll(i, j);
        }
    }

    swapAll(i + 1, high);
    return i + 1;
}

void quicksort(int low, int high){
    if(low < high){
        int pivotIndex = partition(low, high);

        quicksort(low, pivotIndex - 1);
        quicksort(pivotIndex + 1, high);
    }
}
int Dpartition(int low, int high){
    string pivot = Name[high];
    int i = low - 1;

    for(int j = low; j < high; j++){
        if(Name[j] > pivot){
            i++;
            swapAll(i, j);
        }
    }

    swapAll(i + 1, high);
    return i + 1;
}

void Dquicksort(int low, int high){
    if(low < high){
        int pivotIndex = Dpartition(low, high);

        Dquicksort(low, pivotIndex - 1);
        Dquicksort(pivotIndex + 1, high);
    }
}
void deleteData(){
    delete [] ID;
    delete [] GPA;
    delete [] Name;
}
void printArrays(){
    for (int i = 0; i < count; i++)
    {
        cout << Name[i] << " " << GPA[i] << " " << ID[i] << endl;
    }
    
}
void printGuestArrays(){
    for (int i = 0; i < count; i++)
    {
        cout << Name[i] << endl;
    }
    
}
        ~Data(){
            delete [] ID;
            delete [] Name;
            delete [] GPA;
        }
};



#endif