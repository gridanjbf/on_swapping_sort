#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "global.h"
#include "utility.h"
#include "allocation.h"
#include "rebalance.h"
#include "insert.h"
#include "sort.h"

int main (void)//otteniamo l'array ordinato
{

file=fopen("out.txt","w+");
FILE * frame_file=fopen("ff.txt","w+");
int i=0;
m=pow(2,20);
int range=1024;
init(range);
alloc_segment(0);//alloco il primo segmento sigma0
for(i=0;i<m;i++)
insert(array[i],i);
sort_segment(pointer_memory[0]);//ordino sigma0
for(i=1;i<R;i++)
if(pointer_memory[i]!=0)//se l'elemento della frame memory è attivo e dunque vi è associato un segmento
{
array[last_added]=frame_memory[i-1];//aggiungo ai
last_added++;
sort_segment(pointer_memory[i]);//ordino il segmento corrispondente
}
for(i=0;i<m-1;i++)//check se l'ordinamento è andato a buon fine
if(array[i]>array[i+1])
printf("%d & %d\n",array[i],array[i+1]);

free_all();


}

