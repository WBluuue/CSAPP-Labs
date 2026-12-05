#include "cachelab.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <getopt.h>
#include <limits.h>
#include <errno.h>

typedef struct
{
    int valid;
    uint64_t tag,last_used;
} Line;

static void usage(const char* name)
{
    printf("Usage: %s [-hv] -s <num> -E <num> "
           "-b <num> -t <file>\n",name);
}

static int number(const char* str)
{
    char* end;

    errno=0;
    long v=strtol(str,&end,10);

    if(errno || end==str || *end ||
       v<0 || v>INT_MAX)
        return -1;

    return (int)v;
}

static Line* cache;
static int s=-1,E=-1,b=-1,verbose;
static int hits,misses,evictions;
static uint64_t tick=0;

static void access_cache(uint64_t addr)
{
    uint64_t set=(addr>>b)&((UINT64_C(1)<<s)-1);
    uint64_t tag=addr>>(s+b);

    Line* lines=cache+set*(size_t)E;
    Line* empty=NULL;
    Line* victim=NULL;

    ++tick;

    for(int i=0;i<E;++i)
    {
        Line* line=&lines[i];

        if(!line->valid)
        {
            if(!empty)
                empty=line;
        }
        else
        {
            if(line->tag==tag)
            {
                ++hits;
                line->last_used=tick;

                if(verbose) printf(" hit");

                return;
            }

            if(!victim ||
               line->last_used<victim->last_used)
                victim=line;
        }
    }

    ++misses;

    if(verbose) printf(" miss");

    Line* dst=empty;

    if(!dst)
    {
        dst=victim;
        ++evictions;

        if(verbose) printf(" eviction");
    }

    *dst=(Line){1,tag,tick};
}

int main(int argc,char** argv)
{
    int opt;
    const char* path=NULL;

    while((opt=getopt(
        argc,argv,"hvs:E:b:t:"
    ))!=-1)
    {
        switch(opt)
        {
            case 'h': usage(argv[0]); return 0;
            case 'v': verbose=1; break;
            case 's': s=number(optarg); break;
            case 'E': E=number(optarg); break;
            case 'b': b=number(optarg); break;
            case 't': path=optarg; break;
            default: usage(argv[0]); return 1;
        }
    }

    if(s<0 || s>63 || b<0 || b>63 ||
       s+b>=64 || E<=0 || !path ||
       optind!=argc)
    {
        usage(argv[0]);
        return 1;
    }

    uint64_t S=UINT64_C(1)<<s;

    if(S>SIZE_MAX/sizeof(Line)/(size_t)E)
        return 1;

    FILE* fp=fopen(path,"r");

    if(!fp)
    {
        perror(path);
        return 1;
    }

    cache=calloc((size_t)S*E,sizeof(Line));

    if(!cache)
    {
        perror("calloc");
        fclose(fp);
        return 1;
    }

    char line[256],op;
    uint64_t addr;
    int size;

    while(fgets(line,sizeof(line),fp))
    {
        if(sscanf(line," %c %" SCNx64 ",%d",
                  &op,&addr,&size)!=3)
            continue;

        if(op!='L' && op!='S' && op!='M')
            continue;

        if(verbose)
            printf("%c %" PRIx64 ",%d",
                   op,addr,size);

        access_cache(addr);

        if(op=='M')
            access_cache(addr);

        if(verbose) putchar('\n');
    }

    int error=ferror(fp);

    fclose(fp);
    free(cache);

    if(error)
        return 1;

    printSummary(hits,misses,evictions);

    return 0;
}