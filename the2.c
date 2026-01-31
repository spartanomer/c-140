#include <stdio.h>
#include <stdlib.h>

int transform_name(const char *name)
{
	int length,i=0,j,sum=0;
	while(name[i]!='\0'){
		i++;
	}
	length=i;
    for(j=0;j<length;j++){
    	sum+=((j+1)*(j+1))*name[j];
	}
    return sum;
}

int** initialize_storage(int IA_size, int DA_size, int** DA_sizes)
{
    int **depo;
    int i=0,k,a;
    depo=(int**)calloc(IA_size,sizeof(int*));
    k=IA_size;
	a=IA_size-1;
    while(k!=0){
    	depo[i++]=(int*)calloc(DA_size,sizeof(int));
    	k--;
	}
	*DA_sizes=(int*)malloc(IA_size*sizeof(int));
	while(a>=0){
		(*DA_sizes)[a]=DA_size;
		a--;
	}
    return depo;
}

void print_storage(int** storage, int IA_size, int* DA_sizes)
{
    int i,j=0;
    
	for(i=0;i<IA_size;i++){
		printf("%d ->",i);
		for(j=0;j<DA_sizes[i];j++){
			printf(" %d",storage[i][j]);
		}
		printf("\n");
	}
}

void insert(int** storage, int IA_size, const char* name, int* DA_sizes)
{
    int mod,code,i,j=0,k;
    code=transform_name(name);
    mod=code%IA_size;
    for(i=0;i<DA_sizes[mod];i++){
        if(storage[mod][i]==0){
            j++;
        }
    }
    if(j==0){
        DA_sizes[mod]=DA_sizes[mod]*2;
        storage[mod]=(int*)realloc(storage[mod],sizeof(int)*DA_sizes[mod]*2);
        storage[mod][DA_sizes[mod]/2]=code;
        for(k=DA_sizes[mod]/2+1;k<DA_sizes[mod];k++){
            storage[mod][k]=0;
        }
    }
    else{
        storage[mod][DA_sizes[mod]-j]=code;
    }
}

void insert2(int** storage, int IA_size, int name_code, int* DA_sizes)
{
    int mod,i,j=0,k;
    mod=name_code%IA_size;
    for(i=0;i<DA_sizes[mod];i++){
        if(storage[mod][i]==0){
            j++;
        }
    }
    if(j==0){
        DA_sizes[mod]=DA_sizes[mod]*2;
        storage[mod]=(int*)realloc(storage[mod],sizeof(int)*DA_sizes[mod]*2);
        storage[mod][DA_sizes[mod]/2]=name_code;
        for(k=DA_sizes[mod]/2+1;k<DA_sizes[mod];k++){
            storage[mod][k]=0;
        }
    }
    else{
        storage[mod][DA_sizes[mod]-j]=name_code;
    }
}

void fill_new_storage(int** storage, int IA_size, int** new_storage, int* DA_sizes, int** new_DA_sizes) {
    int i,j;
    for (i = 0; i < IA_size/2; i++) {
        for (j = 0; j < DA_sizes[i]; j++) {
            if (storage[i][j] != 0) {
                insert2(new_storage, IA_size, storage[i][j], *new_DA_sizes);
            }
        }
    }
}

void resize_IA(int*** storage, int* IA_size, int DA_size, int** DA_sizes)
{
    int i,sum=0,j,h;
    int *newDA_sizes;
    int newIA_size;
    int **newstorage;
    for(i=0;i<*IA_size;i++){
        sum+=(*DA_sizes)[i];
    }
    if(((*IA_size)*DA_size)*1.5<=sum){
        newIA_size=(*IA_size)*2;
        newstorage=initialize_storage(newIA_size, DA_size, &newDA_sizes);
        fill_new_storage(*storage, newIA_size, newstorage, *DA_sizes, &newDA_sizes);
        
        for(h=0;h<*IA_size;h++){
            free((*storage)[h]);
        }
        free(*storage);
        *storage = (int **)malloc(newIA_size * sizeof(int *));
        for (i = 0; i < newIA_size; i++) {
            (*storage)[i] = (int *)calloc(newDA_sizes[i], sizeof(int));
            for (j = 0; j < newDA_sizes[i]; j++) {
                (*storage)[i][j] = newstorage[i][j];
            }
        }
         for(h=0;h<newIA_size;h++){
            free((newstorage)[h]);
        }
        free(newstorage);
        free(*DA_sizes);
        *DA_sizes = newDA_sizes;
        *IA_size=newIA_size;
    }
}