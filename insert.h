// inserisce l'elemento a  nel corretto segmento la posizione lasciata libera nell'array viene riempita con un buffer element
void insert(int a,int i)
{


    int h=0;
    int k=0;
    int j=0;
    int l=0;
    int * sigmak;
    if(f==0)//se ancora non c'è un campione inserisci l'elemento in sigma0;
    {

     sigmak=pointer_memory[0];
     h=binary_search_2(buffer_separator,sigmak,1,s);


    }
    else
    {

    j=left_most_binary_search(a,frame_memory,r,g,0,g-1);//trova il blocco adatto
    k=block_binary_search(a,frame_memory,(j*r),(j*r)+(r-1));//trova la posizione adatta nel blocco




    sigmak=pointer_memory[k];//ottieni il segmento leggendo la memoria di puntatori
    h=binary_search_2(buffer_separator,sigmak,1,s);//ottieni l'indice in cui inserire l'elemento nel segmento utilizzando
    //una binarhy search 2 sul buffer separator

    }
     sigmak[h]=a;
     array[i]=buffer_separator+1;

    if(h==s)//se il segmento è pieno
    rebalance_segment(j,k,a);
}
