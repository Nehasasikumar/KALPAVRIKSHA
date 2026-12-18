#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<limits.h>
#include<ctype.h>

#define MAX 100000

int getIndex(char c){
    if(c>='A' && c<='Z') return c - 'A';
    return c-'a' + 26;
}

char * Evidence_Window(char s[],char t[]){
    int slen = strlen(s);
    int tlen = strlen(t);
    int sfreq[52] = {0};
    int tfreq[52] = {0};
    int formed = 0, required = 0;
    for(int i = 0; i < tlen; i++){
        int idx = getIndex(t[i]);
        if (tfreq[idx] == 0) required++;
        tfreq[idx]++;
    }
    int left = 0;
    int start = 0;
    int minLen = INT_MAX;
    int x,y;
    for(int i = 0; i < slen; i++){
        int id = getIndex(s[i]);
        sfreq[id]++;
        if(tfreq[id]>0 && tfreq[id]==sfreq[id]) formed++;
        while(formed == required){
            int windowLen = i - left + 1;
            if(windowLen < minLen){
                    minLen = windowLen;
                    start = left;
                    x = start;
                    y = i;
            }
            int leftidx = getIndex(s[left]);
            sfreq[leftidx] --;
            if(tfreq[leftidx] > 0 && sfreq[leftidx] < tfreq[leftidx]) formed--;
            left++;
        }
        
    }
    if(minLen == INT_MAX){
        char *result = malloc(1);
        printf("NOT FOUND");
        return result;
    }
    char *result = malloc(minLen + 1);
    strncpy(result, s+start,minLen);
    result[minLen] = '\0';
    printf("%d %d\n",x,y);
    return result;
}

int main(){
    char s[MAX], t[MAX];
    fgets(s,sizeof(s),stdin);
    fgets(t,sizeof(t),stdin);
    s[strcspn(s,"\n")] = '\0';
    t[strcspn(t,"\n")] = '\0';
    int notvalid1 = 0;
    for(int i = 0; s[i] != '\0'; i++){
        if(!isalpha((unsigned int)s[i])){
            notvalid1 = 1;
            break;
        }
    }
    if (notvalid1){
        printf("Invalid input");
        return 0;
    }
    int notvalid2 = 0;
    for(int i = 0; t[i] != '\0'; i++){
        if(!isalpha((unsigned int)t[i])){
            notvalid2 = 1;
            break;
        }
    }
    if (notvalid2){
        printf("Invalid input");
        return 0;
    }
    printf("%s",Evidence_Window(s,t));
    }
