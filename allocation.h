
//dovrei allocare inizialmente già tutta la segment memory
//cambio metodo di allocazione per trattare ogni segmento separatamente avvantaggiandeomi così nel mantenere
//il segmento utilizzabile implicitamente come un heap
int * alloc_segment(int l)//alloca un segmento riempiendolo di buffer element
{
int i=0;
int * new_segment=(int *)calloc(s+1,sizeof(int));
pointer_memory[l]=new_segment;
new_segment[0]=buffer_separator+1000;
for(i=1;i<=s;i++)
new_segment[i]=buffer_separator+1;
if(l!=0)
f++;
}
void alloc_memory()//alloco la frame memory riempiendola di buffer elements e alloco la memoria di puntatori
{
buffer_separator=get_buffer_separator(array,m);
frame_memory=(int *)calloc(R,sizeof(int)); // il +1 rappresenta la locazione extra per la hole
int i=0;
    for(i=0;i<R;i++)
    frame_memory[i]=buffer_separator+1;
    pointer_memory=(int **)calloc(R+1,sizeof(int *));

}
void init(int range)//inizializzo l'algoritmo generando un array in input di numeri casuali modulo range
{
array=(int *)calloc(m,sizeof(int));
s=pow(log2(m),4);
if(s%2==0)s+=1;
r=1+(1+log2((2*m)/s));
r_shp=pow(2,r-1);
g=1;
R=r*r_shp;
array=generate_input_for_array(m,range);
alloc_memory();
alloc_tree();//alloco l'albero che rappresenta la frame memory quando essa deve essere ribilanciata
t=pow(log2(m),4/5) +1;
}
void free_all()//libero la memoria alla  fine dell'algoritmo
{
    int i=0;
    free(frame_memory);
    for(i=0;i<R;i++)
    free(pointer_memory[i]);
    free(array);
    free(pointer_memory);
    free(bt);

}

//init(m);
//return 0;

