void print_frame_memory()
{
    int b=0;
    int i=0;
    for(i=0;i<R;i++)
    {
        if(i%r==0)
        {
        printf("blocco %d\n",b+1);
        b++;
        }
     printf("%d\n",frame_memory[i]);
    }
}
void print_fm_in_file(FILE * file)
{
    int b=0;
    int i=0;
    for(i=0;i<R;i++)
    {
        if(i%r==0)
        {
        fprintf(file,"blocco %d\n",b+1);
        b++;
        }
     fprintf(file,"%d\n",frame_memory[i]);
    }
}

void qs(int * arr,int l, int h)//ordina A[l---h]
{


        int i=l;
        int j=h;
        int pivot=arr[l];
        int temp=0;
        int g=0;
        do
        {
            while(arr[i]<pivot)i++;
            while(arr[j]>pivot)j--;
            if(i<=j) // se i == j inutile lo scambio ma necessario comunque l'incremento ed il decremento :)
            {
                temp=arr[i];
                arr[i]=arr[j];
                arr[j]=temp;
                i++;
                j--;
            }

        }while(i<=j);



         if(l<j)
         qs(arr,l,j);
         if(i<h)
         qs(arr,i,h);


}
//algoritmo utilizzato per calcolare il mediano (k=s/2+1)
int select_for_segment(int * arr,int l,int h, int k)//algoritmo che ritorna l'indice del mediano dell'array arr
{
       if(h-l==0)return h;
       int temp=0;
       int i=0;
       int p=0;//cardinalità dell'array A1 ottenuta come storeIndex-l;
       int pivot=arr[h];
       int storeIndex=l;
       //<PARTIZIONAMENTO>/*A1 pivot A2 dove A1: a|a<pivot A2: a|a>pivot
        for (i=l;i<h;i++)
        {


            if(arr[i]<pivot)
            {

                 temp=arr[i];
                arr[i]=arr[storeIndex];
                arr[storeIndex]=temp;
                storeIndex++;
             }
        }

              // Move pivot to its final place

        arr[h]=arr[storeIndex];
        arr[storeIndex]=pivot;
        //</PARTIZIONAMENTO>
        //<CONDIZIONI DI RICORSIONE>
         p=(storeIndex-l);//numero di elementi minori del pivot
         if(p+1==k)
         return h;//ritorna la posizione del mediano nel segemento
         else if(k<=p)
         return select_for_segment(arr,l,storeIndex-1,k);
         else
         return select_for_segment(arr,storeIndex+1,h,k-p-1);
         //</CONDIZIONI DI RICORSIONE>

}
void print_array_in_file(int * arr,int n, FILE *fp)
{
int i=0;
fprintf(fp,"\n");
    for(i=0;i<n;i++)
    {
    fprintf(fp,"%d\n",arr[i]);
    }

}
void print_array(int * arr,int n)
{
int i=0;
for(i=0;i<n;i++)
printf("%d\n",arr[i]);
}
void print_segment(int * arr,int n)
{
int i=0;
for(i=1;i<=n;i++)
printf("%d\n",arr[i]);
}

int get_buffer_separator(int * arr, int n)//OTTENGO IL BUFFFER SEPARATOR SCELTO COME max(ARR) + 1;
{
int max=arr[0];
int i=0;
    for(i=1;i<n;i++)
    if(max<arr[i])
     max=arr[i];
     return max+1;
}

int binary_search(int x ,int * arr,int l,int h)//LA CLASSICA RICERCA BINARIA
{
    int m=0;
    if(l>h)return -1;
    else
    {
        m=(h+l)/2;
        if(arr[m]==x)
        return m;
        else if(arr[m]<x)
        return binary_search(x,arr,m+1,h);
        else if(arr[m]>x)
        return binary_search(x,arr,l,m-1);
   }
}
int binary_search_2(int x ,int * arr,int l,int h)
/*

return:
indice di x se x e' presente nell'array
indice di dove si dovrebbe trovare x se x non è presente nell'array
ed in particolare
se x>arr[n] ritorna n+1;
se x<arr[1] ritorna 1;
dove arr=[1..n]

*/
{
    int m=0;

    if(l>h)return l;
    else
    {
        m=(h+l)/2;

        if(arr[m]==x)
        return m;
        else if(arr[m]<x)
        return binary_search_2(x,arr,m+1,h);
        else if(arr[m]>x)
        return binary_search_2(x,arr,l,m-1);
   }
}
int * generate_input_for_array(int size,int k)//generazione casuale di input %k per array [0...size-1]
{
    srand(time(NULL));
    int * array=malloc(size*sizeof(int));
    int i=0;
    for(i=0;i<size; i++)
    {
        array[i]=rand() %k;
    }
    return array;
}
int * generate_input_for_segment(int size,int k)//generazione casuale di input %k per segmenti [1...size]
{
    int i=0;
    srand(time(NULL));
    int * array=malloc(size*sizeof(int)+1);
    array[0]=buffer_separator+1000;
    for(i=1;i<=size; i++)
    {
        array[i]=rand() %k;
    }
    return array;
}

int block_binary_search(int x, int * arr, int l, int h)// return k : ak<a<=k+1
//serve per fare la ricerca nel campione
{

 int index=binary_search_2(x,arr,l,h);

 if(arr[index]==x)
 return index+1;
 else return index;
}
int left_most_binary_search(int x,int * arr,int r,int g,int l, int h)//ricerca binaria sulle posizioni più a sinistra di ogni blocco
//ritorna il blocco j tale che a1j<x<=a1j+1
{
if(g<2) return 0;// se c'è un solo blocco
if(x>arr[(g-1)*r])return g-1;
//lavoro sui  g blocchi che vanno 0 a g-1 e per il check moltiplico semplicemente per r
    else
    {
      if(l>h)return l;
      int m=(l+h)/2;
      int t=m*r;//moltiplico per ottenere gli elementi su cui verificare le condizioni
      if(arr[t]<x && x<=arr[t+r]) return m;
      else if(x>arr[t+r]) return left_most_binary_search(x,arr,r,g,m+1,h);
      if(x<=arr[t]) return left_most_binary_search(x,arr,r,g,l,m-1);
    }



}


int *generate_sorted_input_for_segment(int n)
{
    int i=1;
    int * arr=(int*)calloc(n+1,sizeof(int));
    for(i=1;i<=n;i++)
    arr[i]=i;
    return arr;

}
int *generate_sorted_input_for_array(int n)
{
    int i=1;
    int * arr=(int*)calloc(n+1,sizeof(int));
    for(i=1;i<=n;i++)
    arr[i]=i;
    return arr;

}


