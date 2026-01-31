#include <stdio.h>
#include <stdlib.h>
#include "lab3.h"

/*
    TASK 0 - print array
*/
void print_integer_array(int* array)
{
    int i=0;
    printf("%d",array[i]);
    while(array[i+1]!=-1){
        printf(", %d",array[i+1]);
        i++;
    }
    printf("\n");
}

/*
    TASK 1 - stack push
    Add a value to the top of the stack.
*/
void push(int* stack, int value)
{
    int i=0,j,length=0;
    while(stack[i]!=-1){
        i++;
    }
    length=i+1;
    
    stack=(int*)realloc(stack,sizeof(int)*(length+1));
    for(j=length;j>0;j--){
        stack[j]=stack[j-1];
    }
    stack[0]=value;
}

/*
    TASK 2 - stack pop
    Remove and return the value at the top of the stack.
*/
int pop(int* stack)
{
    int a,i=0,length=0,j;
    a=stack[0];
    
    while(stack[i]!=-1){
        i++;
    }
    length=i+1;
    
    for(j=0;j<length-1;j++){
        stack[j]=stack[j+1];
    }
    
    stack=(int*)realloc(stack,sizeof(int)*(length-1));
    
    return a;
}


/*
    TASK 3 - stack top
    Return the value at the top of the stack without removing it.
*/
int top(int* stack)
{
    return stack[0];
}

/*
    TASK 4 - stack reverse
    Reverse the contents of the stack.
*/
void reverse(int* stack)
{
    int *dstack;
    int i=0,j,length=0,k,b;
    
    while(stack[i]!=-1){
        i++;
    }
    length=i+1;
    
    dstack=(int*)malloc(sizeof(int)*length);
    
    for(j=0;j<length;j++){
        dstack[j]=stack[j];
    }
    b=length-2;
    for(k=0;k<length-1 && b>=0;k++){
        stack[k]=dstack[b];
        b--;
    }
    
}
