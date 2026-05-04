#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define F "students.dat"
struct S{int r;char n[50];float m[3],t;};

void add(){
    struct S s;FILE*f=fopen(F,"ab");
    printf("Roll:");scanf("%d",&s.r);getchar();
    printf("Name:");fgets(s.n,50,stdin);
    s.n[strcspn(s.n,"\n")]=0;s.t=0;
    for(int i=0;i<3;i++){printf("Mark%d:",i+1);scanf("%f",&s.m[i]);s.t+=s.m[i];}
    fwrite(&s,sizeof(s),1,f);fclose(f);printf("Added!\n");
}

void show(){
    struct S s;FILE*f=fopen(F,"rb");
    if(!f){printf("No records\n");return;}
    while(fread(&s,sizeof(s),1,f))
        printf("%d %s %.2f %.2f %.2f Total:%.2f\n",s.r,s.n,s.m[0],s.m[1],s.m[2],s.t);
    fclose(f);
}

void rank(){
    FILE*f=fopen(F,"rb");if(!f){printf("No records\n");return;}
    fseek(f,0,SEEK_END);int n=ftell(f)/sizeof(struct S);rewind(f);
    struct S*st=malloc(n*sizeof(struct S));fread(st,sizeof(struct S),n,f);fclose(f);
    for(int i=0;i<n-1;i++)for(int j=0;j<n-i-1;j++)
        if(st[j].t<st[j+1].t){struct S t=st[j];st[j]=st[j+1];st[j+1]=t;}
    for(int i=0;i<n;i++)printf("%d. %s %.2f\n",i+1,st[i].n,st[i].t);
    free(st);
}

int main(){
    int c;
    while(1){printf("\n1.Add 2.Show 3.Rank 4.Exit:");scanf("%d",&c);
    if(c==1)add();else if(c==2)show();else if(c==3)rank();else return 0;}
}
