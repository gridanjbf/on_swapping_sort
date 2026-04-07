
int move_median_to_the_end(int * segment,int segment_size)//trovo il mediano e lo muovo alla fine del segmento e lo ritorna
{

int med_index=select_for_segment(segment,1,s,(segment_size/2)+1);
int temp=segment[segment_size];
segment[segment_size]=segment[med_index];
segment[med_index]=temp;
return segment[segment_size];//ora il mediano e' alla fine
}
void halving_segment(int * sigmak,int * sigmanew,int amed,int s)//ripartisce un segmento spostando parte degli elementi
//in un altro segmento
{
    int large_moved=0;
    int u=1;
    int U=s-1;
    //la parte da analizzare va sempre da u ad U
    int c=0;
    int c1=0;
    int a=0;
    int i=0;
     int left_most_buff=1;
    //conto i minori di amed
    for(i=1;i<s;i++)
    {

      if(sigmak[i]<amed)
      c++;
    }
    c1=(s/2)-c;
    //e ottengo gli uguali ad amed sfruttando la definizione di rango
    sigmak[s]=buffer_separator+1;


    while(large_moved<s/2)//finchè non ne ho spostati s/2
    {

        a=sigmak[U];
        if(a>amed ||(a==amed && c1<=0))//se l'attuale elemento e' large
        {
            sigmak[U]=sigmanew[left_most_buff];
            sigmanew[left_most_buff]=a;//sposto l'elemento nel nuovo segmento
        }
        else if(a<amed || (a==amed && c1>0))//se e' small
        {
            //scorro da sinistra a destra la parte che deve essere ancora processata (da u ad U)
            while((sigmak[u]<amed || (sigmak[u]==amed && c1>0)))//tutti gli small restano in sigmak
            {
            if(sigmak[u]==amed)c1--;
            u++;
            }
                //trovato il primo large a' lo sposto nel nuovo segmento e metto
                sigmak[U]=sigmanew[left_most_buff];
                sigmanew[left_most_buff]=sigmak[u];
                sigmak[u]=a;//muovo a(elemento attuale) nel posto lasciato da a'


        }
        U--;
        large_moved++;
        left_most_buff++;

    }

}
int overflows(cbtNode * node)//conta gli active elements preseni nel sub_array associato al nodo
//effettuando una ricerca binaria sulle r locazioni di ogni blocco formante il sub array
{
    int actives_sum=0;
    int start=node->start;
    int i=0;
    int buff_index=0;
    int actives=0;

    while(start-1!=(node->end))
    {

        buff_index=binary_search_2(buffer_separator,frame_memory,start,start+(r-1));
        actives=buff_index-start;
        actives_sum+=actives;

          start=start+r;

    }



    return actives_sum;//ritorna a(v) numero di elementi attivi nella sequenza associata a node
}
void build_cbt(cbt * bt,cbtNode * node)//costruisce l'albero binario che rappresenta la frame memory
{
node->left=(cbtNode *)calloc(1,sizeof(cbtNode));
node->right=(cbtNode *)calloc(1,sizeof(cbtNode));
    if((node->end - node->start)==r-1)
    {
        bt->leaves[count]=node;
        count++;//ho incrementato il numero di foglie
        return;
    }

node->left->father=node;
node->right->father=node;
node->left->start=node->start;
node->left->end=(node->end + node->start )/2;
node->right->start=(node->left->end) +1;
node->right->end=node->end;
bt->size=bt->size +2;
build_cbt(bt,node->left);
build_cbt(bt,node->right);

}

void add_root(cbt * bt)// aggiunge la root all'albero binario
{
bt->root=(cbtNode*)calloc(1,sizeof(cbtNode));
bt->root->start=0;
bt->root->end=R-1;
bt->size++;
}


void alloc_tree()
{

    bt=(cbt*)calloc(1,sizeof(cbt));
    bt->leaves=(cbtNode **)calloc(r_shp,sizeof(cbtNode*));
    int i=0;
    for(i=0;i<r_shp;i++)
    bt->leaves[i]=(cbtNode*)calloc(1,sizeof(cbt));
    add_root(bt);
    build_cbt(bt,bt->root);

    }
void move(cbtNode * node)//addossa gli active elements nelle prime a(v) locazioni a destra della sequenza associata al nodo in analisi
{
   int end=node->end;//indice che indica la posizione in cui addossare l'emento
    int index=node->end-1;
    int temp=0;
    int * ptemp;
    while(index>=node->start)
    {
        if(frame_memory[index]<buffer_separator)
        {

            temp=frame_memory[index];
            ptemp=pointer_memory[index+1];
            frame_memory[index]=frame_memory[end];
            pointer_memory[index+1]=pointer_memory[end+1];
            frame_memory[end]=temp;
            pointer_memory[end+1]=ptemp;
            end--;

        }
        index--;

    }
}
void redistribute(cbtNode * node,int num_actives,int level)//ridistribuisce gli active elements più uniformemente nella sequenza
{
// ad+1 elementi nella parte sinistra dei primi am blocchi
//ad elementi nella parte sinistra dei restanti 2^i-am blocchi
    int exp=pow(2,level);

    int ad=num_actives/exp;
    int total_blocks=pow(2,level);//2^i blocchi totali della sequenza
    int am=num_actives%exp;
    int block_start=node->start;
    int block_filled=0;
    int index=node->start;
    int place_here_active=block_start;
    int temp=0;
    int moved_back=0;

    for(block_filled=0;block_filled<am;block_filled++)
    {
        moved_back=0;


        while(moved_back<ad+1)//i primi ad+1
        {

              if(frame_memory[index]<buffer_separator)//controllo che l'elemento che sto analizzando sia active
              {
              frame_memory[place_here_active]=frame_memory[index];
              frame_memory[index]=buffer_separator+1;
                pointer_memory[place_here_active+1]=pointer_memory[index+1];
              pointer_memory[index+1]=0;
               place_here_active++;
               moved_back++;
              }
                index++;

        }
        //frame_memory[place_here_active+1]=buffer_separator+1;
        //pointer_memory[place_here_active+1]=0;
        block_start+=r;
        index=block_start;
        place_here_active=block_start;

    }

for(block_filled=am;block_filled<total_blocks;block_filled++)
    {
        moved_back=0;


        while(moved_back<ad)
        {

              if(frame_memory[index]<buffer_separator)
              {

              frame_memory[place_here_active]=frame_memory[index];
              frame_memory[index]=buffer_separator+1;
              pointer_memory[place_here_active+1]=pointer_memory[index+1];
              pointer_memory[index+1]=0;
               place_here_active++;
               moved_back++;
              }
                index++;

        }
        //non bisogna fare questa operazione in quanto non esiste più il bs nella frame memory
        //frame_memory[place_here_active+1]=buffer_separator+1;
        //pointer_memory[place_here_active+1]=0;
        block_start+=r;
        index=block_start;
        place_here_active=block_start;

    }

    if(total_blocks>g)//aggiorno la variabile g dato che a seguito di una ridistribuzione potrebbe essere aumentato il
                      //di blocchi attivi

    g=total_blocks;
}

void rebalance_frame_memory(cbt * bt ,int full_leaf)//funzione che ribilancia la frame trovando l'ancestore del blocco pieno j, che non overflowa
//e chiamando su di esso move() e redistribute()
{
cbtNode * node=(cbtNode*)calloc(1,sizeof(cbtNode));
node=bt->leaves[full_leaf];
node=node->father;
int level=1;
int actives_sum=0;
    while((actives_sum=overflows(node))>(pow(2,level)*(r-level)))
    {

        node=node->father;
        level++;

    }
move(node);
redistribute(node,actives_sum,level);
print_fm_in_file(file);

}
/*

j:bloccco dell'elemento ak della frame memory
k:posizione inziale del segmento da ribilanciare e posizione dell'elemento nella frame memory
a:elemento da inserire
la disposizione degli elenmenti potrebbe cambiare a seguito di un ribilanciamento della frame memory
*/
void rebalance_segment(int j,int k,int a)
//ribilancia un segmento spostando il mediano nel campione
{


    //fprintf(frame_file,"la frame memory e' la seguente\n");
    print_fm_in_file(frame_file);
    int amed=0;
    int lmb=0;
    int i=0;
    // fprintf(frame_file,"k vale %d\n",k);
     int * sigmak=pointer_memory[k];
    amed=move_median_to_the_end(sigmak,s);
    lmb=binary_search(buffer_separator+1,frame_memory,j*r,(j*r)+(r-1));
if(lmb==-1)//se il blocco in cui devo inserire il mediano e' pieno
    {
    rebalance_frame_memory(bt,j);
    j=left_most_binary_search(a,frame_memory,r,g,0,g-1);
    k=block_binary_search(a,frame_memory,(j*r),(j*r)+(r-1));
    lmb=binary_search(buffer_separator+1,frame_memory,j*r,(j*r)+(r-1));


    }
    sigmak[s]=frame_memory[lmb];
            for(i=lmb;i>k;i--)//shift di elementi e puntatori associati per posizionare il mediano nella posizione corretta
            {
                frame_memory[i]=frame_memory[i-1];
                pointer_memory[i+1]=pointer_memory[i];
            }
                frame_memory[k]=amed;

      //se invece sto aggiungendo un elemtno alla frame memory ma non in prima posizione


alloc_segment(k+1);//alloco un nuovo segmento salvando  il riferimento nella pointer memory in posizione k+1

int * sigmanew=pointer_memory[k+1];
halving_segment(sigmak,sigmanew,amed,s);

}

