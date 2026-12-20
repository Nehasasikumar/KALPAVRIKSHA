#include <stdio.h>
#include<string.h>

#define MAX 10

void search(int r, int c, int k, char grid[r][c+1], char word[k][MAX+1]){
    for(int w = 0; w < k; w++){
        int dir,row,col;
        int l = strlen(word[w]);
        int flag = 0;
        for(int i = 0; i < r && !flag; i++){
            for(int j = 0; j < c && !flag; j++){
                if(j+l <= c){
                    int match = 1;
                    for(int y=0; y < l; y++){
                        if(grid[i][j+y]!=word[w][y]){
                            match = 0;
                            break;
                        }
                    }
                    if(match){
                    row = i+1;
                    col = j+1;
                    dir = 1;
                    flag = 1;
                }
                }
                if(!flag && i+l<=r){
                    int match = 1;
                    for(int y = 0; y < l; y++){
                        if(grid[i+y][j]!=word[w][y]){
                            match = 0;
                            break;
                        }
                    }
                    if(match){
                        row = i+1;
                        col = j+1;
                        dir = 2;
                        flag = 1;
                    }
                }
            }
        }
        if(!flag){
            printf("%s: Not Found\n",word[w]);
        }
        else{
            if(dir==1){
                printf("%s: Found at (%d,%d) Horizontal\n", word[w],row,col);
            }
            else{
                printf("%s: Found at (%d,%d) Vertical\n", word[w],row,col);
            }
        }
    }
}

int main()
{
    int r,c;
    scanf("%d %d",&r,&c);
    if(r<1 || r>10 || c<1 || c>10){
        printf("Error: Invalid Input");
        return 0;
    }
    getchar();
    char grid[r][c+1];
    for(int i = 0; i < r; i++){
        char line[128];
        if(fgets(line,sizeof(line),stdin)==NULL){
            printf("Error: Invalid Input.");
            return 0;
        }
        if(strchr(line,'\n')==NULL){
            printf("Error: Invalid Input.");
            return 0;
        }
        line[strcspn(line,"\n")]='\0';
        if(strlen(line)!=c){
            printf("Error: Invalid Input.");
            return 0;
        }
        for(int j = 0; j < strlen(line); j++){
            if(line[j]<'a' || line[j]>'z'){
                printf("Error: Invalid Input.");
                return 0;
            }
        }
       strcpy(grid[i],line); 
    }
    int k;
    scanf("%d",&k);
    if(k<1 ||k>10){
        printf("Error: Invalid Input.");
        return 0;
    }
    getchar();
    char words[k][MAX+1];
    for(int i = 0; i < k; i++){
        char text[128];
        if(fgets(text,sizeof(text),stdin)==NULL){
            printf("Error: Invalid Input.");
            return 0;
        }
        if(strchr(text,'\n')==NULL){
            printf("Error: Invalid Input.");
            return 0;
        }
        text[strcspn(text,"\n")]='\0';
        if(strlen(text)>MAX){
            printf("Error: Invalid Input.");
            return 0;
        }
        for(int j = 0; j < strlen(text);j++){
            if(text[j]<'a'||text[j]>'z'){
                printf("Error: Invalid Input.");
                return 0;
            }
        }
        strcpy(words[i],text);
    }
    search(r,c,k,grid,words);
}