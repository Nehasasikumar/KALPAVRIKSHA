#include<stdio.h>
#include<limits.h>

void largestRectangleArea(int* heights, int heightsSize) {
    int stack[heightsSize];
    int top = -1;
    int maxArea = 0;
    int left=-1,right=-1,h=0,l;
    for(int i = 0; i < heightsSize; i++){
        while(top!=-1 && heights[stack[top]]>heights[i]){
            int popped = stack[top];
            top--;
            int width;
            if(top==-1){
               width = i;
               l=0;
            }
            else{
               width = i - stack[top] - 1; 
               l = stack[top] + 1;
            }
            int area = heights[popped] * width;
           if(area > maxArea || (area == maxArea && (l < left || (l == left && i-1 < right)))){
                maxArea = area;
                h = heights[popped];
                left = l;
                right = i-1;
            }
        }
        stack[++top] = i;
    }
    while(top!=-1){
        int popped = stack[top];
        top--;
        int width;
        if(top==-1){
            width = heightsSize;
            l=0;
        }
        else{
            width = heightsSize - stack[top] - 1;
            l = stack[top] + 1;
            
        }
        int area = heights[popped] * width;
        if(area > maxArea || (area == maxArea && (l < left || (l == left && heightsSize-1 < right)))){
            maxArea = area;
            h = heights[popped];
            left = l;
            right = heightsSize - 1;
        }
    }
    printf("%d %d %d %d",maxArea, left, right, h);
}

int main(){
    int n;
    scanf("%d", &n);
    if(n<=0){
        printf("Error: Invalid input");
        return 0;
    }
    int arr[n];
    for(int i = 0; i < n; i++){
        scanf("%d", &arr[i]);
        if(arr[i]<0){
            printf("Error: Invalid input");
            return 0;
        }
    }
    largestRectangleArea(arr,n);
}
