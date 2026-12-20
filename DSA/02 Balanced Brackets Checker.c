#include<stdio.h>
#include<string.h>
#include<ctype.h>

#define MAX 101

int isvalid(char str[], char stack[],int n,int top){
    for(int i = 0; i < n; i++){
        if(str[i]=='{' || str[i] == '(' || str[i] == '['){
            top++;
            stack[top]=str[i];
        }
        else if(str[i]=='}' || str[i] == ')' || str[i] == ']'){
            if(str[i]=='}' && stack[top]!='{'){
                return 0;
            }
            if(str[i]==')' && stack[top]!='('){
                return 0;
            }
            if(str[i]==']' && stack[top]!='['){
                return 0;
            }
            top--;
        }
    }
    return top==-1;
}

int main(){
	char str[MAX];
    char stack[MAX];
    int top=-1;
    scanf("%s",str);
    int l = strlen(str);
    if (l<1){
        printf("Error: Invalid input");
        return 0;
    }
    if(strchr(str,'\n')==NULL && getchar()!='\n'){
        printf("Error: Invalid input");
        return 0;
    }
    for(int i = 0; i < l; i++){
        if(str[i]!='}' && str[i] != ')' && str[i] != ']' && str[i]!='{' && str[i] != '(' && str[i] != '['){
            printf("Error: Invalid input");
            return 0;
        }
    }
    if(isvalid(str,stack,l,top)){
        printf("Balanced");
        return 0;
    }
    else{
        printf("Not Balanced");
        return 0;
    }
}