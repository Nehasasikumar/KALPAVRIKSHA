#include<stdio.h>
#include<string.h>
#include<ctype.h>

#define MAX 21

int isvalid(char word[]){
	if(strlen(word)>MAX){
		return 0;
	}
	else{
		for(int i = 0; word[i]!='\0'; i++){
			if(!isalpha((unsigned int)word[i]) || (word[i]>='A' && word[i]<='Z')){
				return 0;
            }
		}
        return 1;
	}
}

void sort(char names[][MAX], int n){
	for(int i = 0; i < n; i++){
		int valid = 1;
		for(int j = 0; j < n-i-1; j++){
			if(strcmp(names[j],names[j+1])>0){
				char temp[MAX];
				strcpy(temp,names[j]);
				strcpy(names[j],names[j+1]);
				strcpy(names[j+1],temp);
				valid = 0;
			}
		}
		if(valid){
			break;
		}
	}
}

void display(char names[][MAX], int n){
	for(int i = 0; i < n; i++){
		printf("%s\n",names[i]);
	}
}

int main(){
	int n;
	scanf("%d",&n);
	if(n<1 || n>10){
		printf("Error:Invalid input");
		return 0;
	}
	char names[n][MAX];
    getchar();
	for(int i = 0; i < n; i++){
		fgets(names[i], sizeof(names[i]),stdin);
        if(strchr(names[i], '\n') == NULL && getchar() != '\n'){
            printf("Error: Invalid input");
            return 0;
        }
        names[i][strcspn(names[i],"\n")] = '\0';
		if (!isvalid(names[i])){
			printf("Error: Invalid input");
			return 0;
		}	
	}
	sort(names, n);
	display(names,n);
}