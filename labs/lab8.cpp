
#include <iostream>
#include <cstdio>
#include <iomanip>
#include <cstring>
#include <clocale>
using namespace std;

struct Abiturient{
    char surname[40],name[40],patronymic[40];
    int birthYear,exams[3];
    double average;
};

const char* FILE_NAME="abiturient.dat";
const char* TEMP_FILE="temp.dat";

void inputAbiturient(Abiturient& a){
    cout<<"Фамилия: "; cin>>setw(40)>>a.surname;
    cout<<"Имя: "; cin>>setw(40)>>a.name;
    cout<<"Отчество: "; cin>>setw(40)>>a.patronymic;
    cout<<"Год рождения: "; cin>>a.birthYear;
    cout<<"Оценки трех экзаменов: ";
    for(int i=0;i<3;i++) cin>>a.exams[i];
    cout<<"Средний балл аттестата: "; cin>>a.average;
}

void createFile(){
    FILE* f=fopen(FILE_NAME,"wb");
    if(f==NULL){cout<<"Ошибка открытия файла!\n"; return;}
    int n;
    cout<<"Введите количество абитуриентов (не менее 5): "; cin>>n;
    if(n<5){cout<<"Количество записей должно быть не менее 5!\n"; fclose(f); return;}
    for(int i=0;i<n;i++){
        Abiturient a;
        cout<<"\nАбитуриент №"<<i+1<<endl;
        inputAbiturient(a);
        if(fwrite(&a,sizeof(Abiturient),1,f)!=1){
            cout<<"Ошибка записи в файл!\n"; fclose(f); return;
        }
    }
    fclose(f);
    cout<<"\nФайл успешно создан!\n";
}

void printFile(){
    FILE* f=fopen(FILE_NAME,"rb");
    if(f==NULL){cout<<"Ошибка открытия файла!\n"; return;}
    Abiturient a;
    int i=1;
    cout<<"\nСписок абитуриентов:\n";
    while(fread(&a,sizeof(Abiturient),1,f)==1){
        cout<<"\nАбитуриент №"<<i++<<endl;
        cout<<"ФИО: "<<a.surname<<" "<<a.name<<" "<<a.patronymic<<endl;
        cout<<"Год рождения: "<<a.birthYear<<endl;
        cout<<"Оценки: ";
        for(int j=0;j<3;j++) cout<<a.exams[j]<<" ";
        cout<<"\nСредний балл: "<<a.average<<endl;
    }
    if(ferror(f)) cout<<"Ошибка чтения файла!\n";
    fclose(f);
}

int findByNumber(int number){
    FILE* f=fopen(FILE_NAME,"rb");
    if(f==NULL) return -1;
    Abiturient a;
    int i=1;
    while(fread(&a,sizeof(Abiturient),1,f)==1){
        if(i==number){fclose(f); return i-1;}
        i++;
    }
    fclose(f);
    return -1;
}

int findBySurname(const char surname[]){
    FILE* f=fopen(FILE_NAME,"rb");
    if(f==NULL) return -1;
    Abiturient a;
    int i=0;
    while(fread(&a,sizeof(Abiturient),1,f)==1){
        if(strcmp(a.surname,surname)==0){fclose(f); return i;}
        i++;
    }
    fclose(f);
    return -1;
}

void deleteRecord(int number){
    int index=findByNumber(number);
    if(index==-1){cout<<"Запись с таким номером не найдена!\n"; return;}
    FILE* f=fopen(FILE_NAME,"rb");
    FILE* temp=fopen(TEMP_FILE,"wb");
    if(f==NULL||temp==NULL){
        cout<<"Ошибка открытия файла!\n";
        if(f) fclose(f);
        if(temp) fclose(temp);
        return;
    }
    Abiturient a;
    int i=0;
    while(fread(&a,sizeof(Abiturient),1,f)==1){
        if(i!=index && fwrite(&a,sizeof(Abiturient),1,temp)!=1){
            cout<<"Ошибка записи!\n";
            fclose(f); fclose(temp); remove(TEMP_FILE); return;
        }
        i++;
    }
    fclose(f); fclose(temp);
    remove(FILE_NAME);
    if(rename(TEMP_FILE,FILE_NAME)!=0){cout<<"Ошибка замены файла!\n"; return;}
    cout<<"Запись успешно удалена!\n";
}

void addRecord(const char surname[]){
    int index=findBySurname(surname);
    if(index==-1){cout<<"Абитуриент с такой фамилией не найден!\n"; return;}
    Abiturient newA;
    cout<<"\nВведите данные нового абитуриента:\n";
    inputAbiturient(newA);
    FILE* f=fopen(FILE_NAME,"rb");
    FILE* temp=fopen(TEMP_FILE,"wb");
    if(f==NULL||temp==NULL){
        cout<<"Ошибка открытия файла!\n";
        if(f) fclose(f);
        if(temp) fclose(temp);
        return;
    }
    Abiturient a;
    int i=0;
    while(fread(&a,sizeof(Abiturient),1,f)==1){
        if(fwrite(&a,sizeof(Abiturient),1,temp)!=1){
            cout<<"Ошибка записи!\n";
            fclose(f); fclose(temp); remove(TEMP_FILE); return;
        }
        if(i==index && fwrite(&newA,sizeof(Abiturient),1,temp)!=1){
            cout<<"Ошибка записи!\n";
            fclose(f); fclose(temp); remove(TEMP_FILE); return;
        }
        i++;
    }
    fclose(f); fclose(temp);
    remove(FILE_NAME);
    if(rename(TEMP_FILE,FILE_NAME)!=0){cout<<"Ошибка замены файла!\n"; return;}
    cout<<"Запись успешно добавлена!\n";
}

int main(){
    setlocale(LC_ALL,"Russian");
    createFile();
    cout<<"\nИсходное содержимое файла:";
    printFile();
    int number;
    cout<<"\nВведите номер записи для удаления: "; cin>>number;
    deleteRecord(number);
    cout<<"\nСодержимое файла после удаления:";
    printFile();
    char surname[40];
    cout<<"\nВведите фамилию, после которой нужно добавить запись: ";
    cin>>setw(40)>>surname;
    addRecord(surname);
    cout<<"\nИтоговое содержимое файла:";
    printFile();
    return 0;
}
