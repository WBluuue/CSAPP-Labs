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

int main(int argc,char** argv)
{
    int s=-1,E=-1,b=-1,verbose=0,opt;
    const char* path=NULL;

    while((opt=getopt(
        argc,argv,"hvs:E:b:t:"
    ))!=-1)
    {
        switch(opt)
        {
            case 'h':
                usage(argv[0]);
                return 0;

            case 'v':
                verbose=1;
                break;

            case 's':
                s=number(optarg);
                break;

            case 'E':
                E=number(optarg);
                break;

            case 'b':
                b=number(optarg);
                break;

            case 't':
                path=optarg;
                break;

            default:
                usage(argv[0]);
                return 1;
        }
    }

    if(s<0 || s>63 || b<0 || b>63 ||
       s+b>=64 || E<=0 || !path ||
       optind!=argc)
    {
        usage(argv[0]);
        return 1;
    }

    FILE* fp=fopen(path,"r");

    if(!fp)
    {
        perror(path);
        return 1;
    }

    uint64_t mask=(UINT64_C(1)<<s)-1;
    uint64_t offset_mask=(UINT64_C(1)<<b)-1;

    char line[256],op;
    uint64_t addr,records=0,accesses=0;
    int size;

    while(fgets(line,sizeof(line),fp))
    {
        if(sscanf(line," %c %" SCNx64 ",%d",
                  &op,&addr,&size)!=3)
            continue;

        if(op!='L' && op!='S' && op!='M')
            continue;

        uint64_t set=(addr>>b)&mask;
        uint64_t tag=addr>>(s+b);
        uint64_t offset=addr&offset_mask;

        ++records;
        accesses+=op=='M'?2:1;

        if(verbose)
        {
            printf(
                "%c %" PRIx64 ",%d"
                " -> set=%" PRIu64
                " tag=%" PRIx64
                " offset=%" PRIu64 "\n",
                op,addr,size,set,tag,offset
            );
        }
    }

    int error=ferror(fp);
    fclose(fp);

    if(error)
        return 1;

    printf("records:%" PRIu64
           " accesses:%" PRIu64 "\n",
           records,accesses);

    return 0;
}