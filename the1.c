#include <stdio.h>

char pro(char a, char b, char c) {
    if ((a == 'U' && (b == 'U')) && (c == 'U' || c == 'C')) {
        return 'f';
    } 
	else if (((a == 'U'||a=='C') && (b == 'U')) && (c == 'A' || c == 'G'||c=='U'||c=='C')) {
        return 'l';
    } 
	else if ((a == 'U' && b == 'C') && (c == 'U' || c == 'C' || c == 'A' || c == 'G')) {
        return 's';
    } 
	else if ((a == 'A' && b == 'G') && (c == 'U' || c == 'C')) {
        return 's';
    }     
	else if ((a == 'U' && b == 'A') && (c == 'U' || c == 'C')) {
        return 'y';
    } 
	else if ((a == 'U' && b == 'G') && (c == 'U' || c == 'C')) {
        return 'c';
    } 
	else if (a == 'U' && b == 'G' && c == 'G') {
        return 'w';
    } 
	else if ((a == 'C' && (b == 'C')) && (c == 'U' || c == 'C' || c == 'A' || c == 'G')) {
        return 'p';
    } 
	else if ((a == 'C' && (b == 'A')) && (c == 'U' || c == 'C')) {
        return 'h';
    } 
	else if ((a == 'C' && (b == 'A')) && (c == 'A' || c == 'G')) {
        return 'q';
    } 
	else if (((a == 'C') && b == 'G') && (c == 'U' || c == 'C' || c == 'A' || c == 'G')) {
        return 'r';
    } 
	else if (((a=='A') && b == 'G') && (c == 'A' || c == 'G')) {
        return 'r';
    }     
	else if ((a == 'A' && (b == 'U')) && (c == 'U' || c == 'C' || c == 'A')) {
        return 'i';
    } 
	else if (a == 'A' && b == 'U' && c == 'G') {
        return 'm';
    } 
	else if ((a == 'A' && (b == 'A')) && (c == 'U' || c == 'C')) {         /*dna rnaya cevrildikten sonra bu fonksiyonla alınan kodonlar */
        return 'n';                                                                     /*aminoasitlerle eslesir*/
    } 
	else if ((a == 'A' && (b == 'A')) && (c == 'A' || c == 'G')) {
        return 'k';
    } 
	else if ((a == 'A' && (b == 'C')) && (c == 'U' || c == 'C'|| c=='A' || c=='G')) {
        return 't';
    } 
	else if ((a == 'G' && (b == 'U')) && (c == 'U' || c == 'C' || c == 'A' || c == 'G')) {
        return 'v';
    } 
	else if ((a == 'G' && (b == 'C')) && (c == 'U' || c == 'C' || c == 'A' || c == 'G')) {
        return 'a';
    } 
	else if ((a == 'G' && (b == 'A')) && (c == 'U' || c == 'C')) {
        return 'd';
    } 
	else if ((a == 'G' && (b == 'A')) && (c == 'A' || c == 'G')) {
        return 'e';
    } 
	else if ((a == 'G' && (b == 'G')) && (c == 'U' || c == 'C' || c == 'A' || c == 'G')) {
        return 'g';
    } 
	else if ((a=='U') && (b== 'G') && (c== 'A')){
        return '?';
    }
	else if ((a=='U') && (b== 'A') && (c== 'G')){
        return '?';
    }
	else if ((a=='U') && (b== 'A') && (c== 'A')){
        return '?';
    }
    else{
        return 0;
    }
}
int main() {
	char gene[3001],midpro[2900];
    char nuk,aa;
    int i=0,x,z,f,t=0,q,r,p,e,v;
    int intron1b=0,intron1s=0,intron2b = 0,intron2s=0;
    int prolong=0,j=0,k=0,y=0,n=0,genlen=0,h=0,g=0;
    char protein[2901];
    char mrna[3001];
    
    while (nuk= getchar(),nuk!='.') {        
        if (nuk!=' ' && nuk!='\n'){
            gene[i]=nuk;                        /*boşluk ve alt satır kontrollu ve nokta tespitli input girişi aynısı altta protein için de var*/
            i++;
			genlen++;    
			}
       }
	x=genlen-3;
	
    for (k = 0; k < genlen; k++) {
    	if (gene[k] == 'T') {
        	mrna[k] = 'A';
    	} 
		else if (gene[k] == 'G') {
        	mrna[k] = 'C';                                       /*dnayı rnaya cevirme*/
    	} 
		else if (gene[k] == 'A') {
        	mrna[k] = 'U';
        }
		else if (gene[k] == 'C') {
        	mrna[k] = 'G';
    	}
	}

    while (aa= getchar(),aa!='.') {      
        if (aa!=' ' && aa!='\n'){
            protein[y]=aa;
            y++;
            prolong++;
        }
    }
	z=prolong;
	
	while (pro(mrna[j],mrna[j+1],mrna[j+2])==protein[n]){
		j=j+3;
		n++;
	}
	intron1b=j;
	                                                                /*intron1in başı ile intron2 sonu teker teker okuyarak bulma*/
	while (pro(mrna[x-3],mrna[x-2],mrna[x-1])==protein[z-1]){
		x=x-3;
		z--;
	}	
	intron2s=x-1;
	q=(intron1b/3);                                                 
	r=(genlen-intron2s-1)/3-1;
	                                                                /*ortadaki proteini yalınlaştırıp çıkartma t sonradan fazladan 1 arttı*/
	while(t<prolong-r-q , q<prolong-r){
		midpro[t]=protein[q];
		t++;
		q++;
	}
	j++;
	if(t==1){
		
		for(p=0;p<intron2s-intron1b-3;p++){
			if(intron2b != 0){
				break;                                              /*ortadaki kalan aminoasit 1 tane ise breaki garanti olsun diye yazıldı*/
			}
			if(pro(mrna[j],mrna[j+1],mrna[j+2])==midpro[0]){
				intron2b=j+3;
			}
			else {
				j++;
			}
		}
		intron1s = intron2b - 3*t-1;
	}
	else if(t>1){
		
		for(p=0;p<intron2s-intron1b-3;p++){
			if(intron2b != 0){                                      /*aynı olay t 1den buyuk ise*/
				break;
			}
			if(pro(mrna[j],mrna[j+1],mrna[j+2])==midpro[0]){
				for(e=1;e<t;e++){
					if(pro(mrna[j+3],mrna[j+4],mrna[j+5])==midpro[e]){
						j=j+3;
						h++;
						if(e==t-1){                                 /*artı olarak kontrol mekanizması var eyi t-1 e eşit mi değil mi*/
							intron2b=j+3;
							break;
						}
					}
					else{
						e=1;                                        /*yoksa eski hallerine cevirme*/
						h=0;
						j=j-h*3 +1;
						break;
					}
				}
			}
			else{
				j++;
			}
		}
		intron1s = intron2b - 3*t-1;
	}
	
	else if(t==0){

		n=n-1;
		for(p=0;p<intron2s-intron1b-3 ;p++){
			if(pro(mrna[j],mrna[j+1],mrna[j+2])==protein[n]){
				intron1s=j-1;                                   /* t sıfır ise ya baştaki intron çalmıştır*/
				intron2b=j+3;                                       /*for ile baştan kontrol bulduğu zaman ise intron1s solunda 2b ise sağında*/
			}
			else {
				j++;
			}
		}
		intron1b=intron1b-3;
	
		if(intron1b>intron1s || intron1s>=intron2b || intron2b>intron2s){
			j=j+3;
			n=prolong-n-1;                                      /*ya da sondaki çalmıştır aynı yöntemle bu sefer geriden gelerek kontrol et*/
			intron1b=intron1b+3;                 /*eğer baştaki çaldıysa bu ife gelene kadar düzelir yoksa zaten sondan çalınmıştır ve 
			                                      bu ife gelene kadar nonelık bir ifadeye dönüşür ve kontrole takılır ona da bu işlemler uygulanır*/
			v=intron2s;
			v--;
	
			for(p=0;p<intron2s-intron1b-3 ;p++){
				if(pro(mrna[v-2],mrna[v-1],mrna[v])==protein[n]){
					intron2b=v+1;
					intron1s=v-3;
			} else {
				v--;
			}
		}
		intron2s=intron2s+3;
	}	
}
	if(intron1b <= 0 || intron2b <= 0 || intron2s <= 0 || intron1s <= 0  ){
	    printf("NONE\n");
	}
	else if(pro(mrna[genlen-3],mrna[genlen-2],mrna[genlen-1])!='?'){                /*NONE caseler için farklı farklı kontroller*/
	    printf("NONE\n");
	}
	else if(prolong!=(intron1b/3)+((intron2b-intron1s-1)/3)+((genlen-3-intron2s-1)/3)){
	    printf("NONE\n");
	}
	else if(intron1b>intron1s||intron1b>=intron2b||intron1b>=intron2s||intron1s>=intron2b||intron1s>=intron2s||intron2b>intron2s){
		printf("NONE\n");
	}
	else{
	    printf("%d %d %d %d",intron1b,intron1s,intron2b,intron2s);
	}
	return 0;
}