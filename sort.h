//scambia A[i] con A[j]
void swap(int *A, int i,int j)
{
int temp=A[i];
A[i]=A[j];
A[j]=temp;
}
//trova la root minore dell'heap con una ricerca lineare
int get_min_root(int * A)
{
    int i=1;
    int smallest=1;
    for(i=2;i<=t;i++)
    if(A[i]<A[smallest])
    smallest=i;
    return smallest;
}
//trova il figlio minore con una ricerca lineare
int get_min_son(int * A,int e)
{
int k=0;
int smallest=t*e+1;
if(smallest>hk) return -1;//se il nodo attuale è una foglia
for(k=t*e+2;k<=t*e+t && k<=hk;k++)
if(A[k]<A[smallest])
smallest=k;
return smallest;
}
//mantiene la  proprietà dell'heap : v< min{left(v), right(v)}
void heapify(int * A,int i)
{
int smallest=get_min_son(A,i);
if(smallest==-1)return;


    if(A[i]>A[smallest])
    {
    swap(A,i,smallest);
    heapify(A,smallest);
    }
}

void build_heap(int * arr)
{
    int i=0;
    for(i=hk/t;i>=1;i--)
    {
    heapify(arr,i);
    }


}
//estrae il minimo dall'heap(che si trova in una delle radici)
//lo sostituisce con un buffer separator
//heapifizza facendo scendere il buffer separator in basso
int extract_min(int * A)
{
int min_ind=get_min_root(A);//ottengo l’indice della root più piccola
int toreturn=A[min_ind];
A[min_ind]=buffer_separator+1;//Posiziono un buffer _element nella root
heapify(A,min_ind);
return toreturn;

}




void sort_segment(int * segment)
{

int i=0;
hk=binary_search_2(buffer_separator,segment,1,s);
hk=hk-1;//posizione dell'ultimo active eloement del segmento
build_heap(segment);
                    for(i=1;i<=hk;i++)
                    {
                    array[last_added]=extract_min(segment);
                    last_added++;

                    }

}




