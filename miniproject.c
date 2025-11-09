#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void addrecord();
void searchrecord();
void deleterecord();
void displayrecord();
void updaterecord();
struct Passenger{
    char pname[30];
    char pid[9];
    int tno;
    int sclass;
    char destination[30];
    float tcost;
    };
    
int main()
{     
     FILE *fp; 
     int n;
     printf("Enter no.of passengers:");
     scanf("%d", &n);
     struct Passenger s[n];
     for(int i=0; i<n; i++)
     {    
          printf("Enter the details of Passenger : %d\n", i+1);
          printf("Enter Passenger Name:");
          scanf("%s", s[i].pname);
          printf("Enter Passenger ID:");
          scanf("%s", s[i].pid);
          printf("Enter Train NO:");
          scanf("%d", &s[i].tno);
          printf("Enter seatclass:");
          scanf("%d", &s[i].sclass);
          printf("Enter destination:");
          scanf("%s", s[i].destination);
           printf("Enter ticket cost:");
          scanf("%f", &s[i].tcost);
         } 
      for(int i=0; i<n; i++)
     {   
        printf("%20s  %-5s  %-8d %-8d  %-10s %10f\n", s[i].pname, s[i].pid ,s[i].tno, s[i].sclass, s[i].destination,s[i].tcost);  
     }    
     fp = fopen("record.txt", "w");
     fprintf(fp,"%20s  %-5s  %-8s %-8s  %-10s %10s\n", "PASSENGER NAME"," ID","TRAIN NO","SEAT CLASS","DESTINATION", "TICKET COST");
     for (int i=0;i<n;i++){
          fprintf(fp,"%20s  %-5s  %-8d %-8d  %-10s %10f\n", s[i].pname, s[i].pid ,s[i].tno, s[i].sclass, s[i].destination, s[i].tcost);  
     }
     fclose(fp);
    
   int choice;
    while(1)
    {
        printf("\n*****RAILWAY TICKET MANAGEMEMT SYSTEM*****\n");
        printf("1.To Addrecord\n");
        printf("2.To Search any record\n");
        printf("3.To Delete any record\n");
        printf("4.To  Display all records\n");
        printf("5.To Update a record\n");
        printf("6. Exit\n");
        printf("Enter choice:");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1 : 
                    addrecord();
                     break;     
            case 2 : 
                    searchrecord();
                     break; 
            case 3 : 
                    deleterecord(); 
                     break; 
            case 4 : 
                    displayrecord(); 
                     break;      
            case 5 : 
                    updaterecord(); 
                     break; 
            case 6:
                    exit(0);
            default : 
                     printf("Invalid choice\n Please try again later");
         } 
     }
 }   

 void addrecord()
     {
          int num;
          printf("Enter no.of passengers:");
          scanf("%d", &num);
          struct Passenger s[num];
          for(int i=0; i<num; i++)
          {
          printf("Enter Passenger name:");
          scanf("%s", s[i].pname);
          printf("Enter Passenger ID:");
          scanf("%s", s[i].pid);
          printf("Enter TrainNo:");
          scanf("%d", &s[i].tno);
          printf("Enter seatclass:");
          scanf("%d", &s[i].sclass);
          printf("Enter destination:");
          scanf("%s", s[i].destination);
           printf("Enter ticket cost:");
          scanf("%f", &s[i].tcost);
          }
           FILE *fp;
          fp = fopen("record.txt", "a");
      
          for(int i=0; i<num; i++)
          { 
          fprintf(fp,"%20s  %-5s  %-8d %-8d  %-10s %10f\n", s[i].pname, s[i].pid ,s[i].tno, s[i].sclass, s[i].destination, s[i].tcost);
          }
          
          fclose(fp);
           
}

void searchrecord()   
{   FILE *fp;
    fp = fopen("record.txt","r");
    char searchname[30];
    printf("Enter passenger name which you want to search:");
    scanf("%s", searchname);
    int found=0;
    char line[200];
    fgets(line,sizeof(line),fp);
    while (fgets(line,sizeof(line),fp)) 
    {
      if (strstr(line,searchname))
      { 
        printf("Passenger details found\n");
        printf("%s",line);
        found = 1;
        break;
      }
    }
    if(!found)
    {
        printf("%s not found in the file.\n",searchname);
    }
    fclose(fp);
}

void deleterecord()
{    
   FILE *fp;
    char lines[200][300];
    char delname[50];
    int count=0;
    int found2=0;
    fp = fopen("record.txt","r");
    while(fgets(lines[count],sizeof(lines[count]),fp))
    {
        count++;
    }
    fclose(fp);
    printf("Enter the passenger name to delete:");
    scanf("%s",delname);
    fp=fopen("record.txt","w");
    for(int i=0;i<count;i++)
    {
      if(strstr(lines[i],delname))
      {
        found2=1;
        continue;
      }
      fputs(lines[i],fp);
    }
    fclose(fp);
    if(found2)
    {
      printf("%s details deleted successfully\n",delname);
    }
    else
    {
      printf("passenger not found\n");
    }      
}
    
void  displayrecord()
{
    FILE *fp;
    char data[5000];
    fp = fopen("record.txt", "r");
    while(fgets(data, sizeof(data), fp))
      printf("%s", data);
   fclose(fp);
 
}  
      
void updaterecord() 
{
    FILE *fp;
    struct Passenger s[100];
    int count2 = 0, i, found3 = 0;
    char name[30];
    char line[200];

    fp = fopen("record.txt", "r");
    if (fp == NULL) 
    {
        printf("No records found!\n");
        return;
    }

    fgets(line, sizeof(line), fp);
    while (fgets(line, sizeof(line), fp)) 
    {
        if (sscanf(line, "%s %s %d %d %s %f",
                   s[count2].pname, s[count2].pid,
                   &s[count2].tno, &s[count2].sclass,
                   s[count2].destination, &s[count2].tcost) == 6) 
       {
            count2++;
        }
    }
    fclose(fp);

    if (count2 == 0) 
    {
        printf("No passenger data found.\n");
        return;
    }

    printf("Enter passenger name to update: ");
    scanf("%s", name);

    for (i = 0; i < count2; i++)
    {
        if (strcasecmp(s[i].pname, name) == 0)
        {
            found3 = 1;
            printf("\nRecord found!\nEnter new details:\n");
            printf("Passenger ID: ");
            scanf("%s", s[i].pid);
            printf("Train Number: ");
            scanf("%d", &s[i].tno);
            printf("Seat/Class: ");
            scanf("%d", &s[i].sclass);
            printf("Destination: ");
            scanf("%s", s[i].destination);
             printf("Ticket cost:");
            scanf("%f", &s[i].tcost);
            break;
        }
    }

    if (!found3) 
    {
        printf("\n Passenger not found!\n");
        return;
    }

    fp = fopen("record.txt", "w");
    if (fp == NULL) 
    {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp, "%20s  %-5s  %-8s %-8s  %-10s %10s\n", 
            "PASSENGER NAME", "ID", "TRAIN NO", "SEAT CLASS", "DESTINATION", "TICKET COST");

    for (i = 0; i < count2; i++) 
    {
        fprintf(fp, "%20s  %-5s  %-8d %-8d  %-10s %10f\n",
                s[i].pname, s[i].pid, s[i].tno, s[i].sclass, s[i].destination, s[i].tcost);
    }

    fclose(fp);
    printf("\nRecord updated successfully!\n");
}


