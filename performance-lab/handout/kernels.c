/********************************************************
 * Kernels to be optimized for the CS:APP Performance Lab
 ********************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "defs.h"

/* 
 * Please fill in the following team struct 
 */
team_t team = {
    "1",              /* Team name */
    
    "2",     /* First member full name */
    "3",  /* First member email address */

    "",                   /* Second member full name (leave blank if none) */
    ""                    /* Second member email addr (leave blank if none) */
};

/* Compute min and max of two integers, respectively */
static int min(int a, int b) { return (a < b ? a : b); }
static int max(int a, int b) { return (a > b ? a : b); }

/***************
 * ROTATE KERNEL
 ***************/

/******************************************************
 * Your different versions of the rotate kernel go here
 ******************************************************/

char rotate_v4_descr[]="rotate_v4: Blocked with 4-way unrolling";

void rotate_v4(int dim,pixel* src,pixel* dst)
{
    const int B=32;

    int i,j,ii,jj;
    for(jj=0;jj<dim;jj+=B)
    {
        const int j_end=min(dim,jj+B);

        for(ii=0;ii<dim;ii+=B)
        {
            const int i_end=min(dim,ii+B);

            for(j=jj;j<j_end;j++)
            {
                int s=RIDX(ii,j,dim);
                int d=RIDX(dim-1-j,ii,dim);

                for(i=ii;i+3<i_end;i+=4)
                {
                    dst[d]=src[s];
                    dst[d+1]=src[s+dim];
                    dst[d+2]=src[s+2*dim];
                    dst[d+3]=src[s+3*dim];

                    s+=4*dim;
                    d+=4;
                }

                for(;i<i_end;i++)
                {
                    dst[d]=src[s];

                    s+=dim;
                    d++;
                }
            }
        }
    }
}

char rotate_v3_descr[]="rotate_v3: Blocked with incremental indexing";

void rotate_v3(int dim,pixel* src,pixel* dst)
{
    const int B=32;

    int i,j,ii,jj;
    for(jj=0;jj<dim;jj+=B)
    {
        const int j_end=min(dim,jj+B);

        for(ii=0;ii<dim;ii+=B)
        {
            const int i_end=min(dim,ii+B);

            for(j=jj;j<j_end;j++)
            {
                int s=RIDX(ii,j,dim);
                int d=RIDX(dim-1-j,ii,dim);

                for(i=ii;i<i_end;i++)
                {
                    dst[d]=src[s];

                    s+=dim;
                    d++;
                }
            }
        }
    }
}

static inline void rotate_blocked(int dim,pixel* src,pixel* dst,int B)
{
    int i,j,ii,jj;
    for(jj=0;jj<dim;jj+=B)
    {
        const int j_end=min(dim,jj+B);
        for(ii=0;ii<dim;ii+=B)
        {
            const int i_end=min(dim,ii+B);
            for(j=jj;j<j_end;j++)
            {
                for(i=ii;i<i_end;i++)
                {
                    dst[RIDX(dim-1-j,i,dim)]=src[RIDX(i,j,dim)]; 
                }
            }
        }
    }
}

char rotate_b4_descr[]="rotate_b4: Cache blocking 4x4";
void rotate_b4(int dim,pixel* src,pixel* dst)
{
    rotate_blocked(dim,src,dst,4);
}

char rotate_b8_descr[]="rotate_b8: Cache blocking 8x8";
void rotate_b8(int dim,pixel* src,pixel* dst)
{
    rotate_blocked(dim,src,dst,8);
}


char rotate_b16_descr[]="rotate_b16: Cache blocking 16x16";
void rotate_b16(int dim,pixel* src,pixel* dst)
{
    rotate_blocked(dim,src,dst,16);
}


char rotate_b32_descr[]="rotate_b32: Cache blocking 32x32";
void rotate_b32(int dim,pixel* src,pixel* dst)
{
    rotate_blocked(dim,src,dst,32);
}


char rotate_b64_descr[]="rotate_b64: Cache blocking 64x64";
void rotate_b64(int dim,pixel* src,pixel* dst)
{
    rotate_blocked(dim,src,dst,64);
}


char rotate_b128_descr[]="rotate_b128: Cache blocking 128x128";
void rotate_b128(int dim,pixel* src,pixel* dst)
{
    rotate_blocked(dim,src,dst,128);
}

char rotate_v2_descr[]="rotate_v2: Cache blocking 16x16";
void rotate_v2(int dim,pixel* src,pixel* dst)
{
    const int B=16;

    int i,j,ii,jj;
    for(jj=0;jj<dim;jj+=B)
    {
        const int j_end=min(dim,jj+B);
        for(ii=0;ii<dim;ii+=B)
        {
            const int i_end=min(dim,ii+B);
            for(j=jj;j<j_end;j++)
            {
                for(i=ii;i<i_end;i++)
                {
                    dst[RIDX(dim-1-j,i,dim)]=src[RIDX(i,j,dim)]; 
                }
            }
        }
    }
}

char rotate_dispatch_descr[]="rotate_dispatch: Adaptive block size";

void rotate_dispatch(int dim,pixel* src,pixel* dst)
{
    if(dim<=128)
    {
        rotate_b64(dim,src,dst);
    }
    else if(dim<=512)
    {
        rotate_b32(dim,src,dst);
    }
    else
    {
        rotate_v2(dim,src,dst);
    }
}

char rotate_v1_descr[]="rotate_v1: Loop interchange"; 
void rotate_v1(int dim,pixel* src,pixel* dst)
{
    int i,j;
    for(j=0;j<dim;j++)
    {
        for(i=0;i<dim;i++)
        {
            dst[RIDX(dim-1-j,i,dim)]=src[RIDX(i,j,dim)];
        }
    }
}

/* 
 * naive_rotate - The naive baseline version of rotate 
 */
char naive_rotate_descr[] = "naive_rotate: Naive baseline implementation";
void naive_rotate(int dim, pixel *src, pixel *dst) 
{
    int i, j;

    for (i = 0; i < dim; i++)
	for (j = 0; j < dim; j++)
	    dst[RIDX(dim-1-j, i, dim)] = src[RIDX(i, j, dim)];
}

/* 
 * rotate - Your current working version of rotate
 * IMPORTANT: This is the version you will be graded on
 */
char rotate_descr[] = "rotate: Current working version";
void rotate(int dim, pixel *src, pixel *dst)
{
    rotate_dispatch(dim,src,dst);
}

/*********************************************************************
 * register_rotate_functions - Register all of your different versions
 *     of the rotate kernel with the driver by calling the
 *     add_rotate_function() for each test function. When you run the
 *     driver program, it will test and report the performance of each
 *     registered test function.  
 *********************************************************************/

void register_rotate_functions() 
{
    add_rotate_function(&naive_rotate, naive_rotate_descr);   
    add_rotate_function(&rotate, rotate_descr);   
    /* ... Register additional test functions here */
    add_rotate_function(&rotate_v1,rotate_v1_descr);
    add_rotate_function(&rotate_v2, rotate_v2_descr);
    
    add_rotate_function(&rotate_b4, rotate_b4_descr);
    add_rotate_function(&rotate_b8, rotate_b8_descr);
    add_rotate_function(&rotate_b16, rotate_b16_descr);
    add_rotate_function(&rotate_b32, rotate_b32_descr);
    add_rotate_function(&rotate_b64, rotate_b64_descr);
    add_rotate_function(&rotate_b128, rotate_b128_descr);
    
    add_rotate_function(&rotate_v3, rotate_v3_descr);
    add_rotate_function(&rotate_v4, rotate_v4_descr);

    add_rotate_function(&rotate_dispatch,rotate_dispatch_descr);
}


/***************
 * SMOOTH KERNEL
 **************/

/***************************************************************
 * Various typedefs and helper functions for the smooth function
 * You may modify these any way you like.
 **************************************************************/

/* A struct used to compute averaged pixel value */
typedef struct {
    int red;
    int green;
    int blue;
    int num;
} pixel_sum;

/* 
 * initialize_pixel_sum - Initializes all fields of sum to 0 
 */
static void initialize_pixel_sum(pixel_sum *sum) 
{
    sum->red = sum->green = sum->blue = 0;
    sum->num = 0;
    return;
}

/* 
 * accumulate_sum - Accumulates field values of p in corresponding 
 * fields of sum 
 */
static void accumulate_sum(pixel_sum *sum, pixel p) 
{
    sum->red += (int) p.red;
    sum->green += (int) p.green;
    sum->blue += (int) p.blue;
    sum->num++;
    return;
}

/* 
 * assign_sum_to_pixel - Computes averaged pixel value in current_pixel 
 */
static void assign_sum_to_pixel(pixel *current_pixel, pixel_sum sum) 
{
    current_pixel->red = (unsigned short) (sum.red/sum.num);
    current_pixel->green = (unsigned short) (sum.green/sum.num);
    current_pixel->blue = (unsigned short) (sum.blue/sum.num);
    return;
}

/* 
 * avg - Returns averaged pixel value at (i,j) 
 */
static pixel avg(int dim, int i, int j, pixel *src) 
{
    int ii, jj;
    pixel_sum sum;
    pixel current_pixel;

    initialize_pixel_sum(&sum);
    for(ii = max(i-1, 0); ii <= min(i+1, dim-1); ii++) 
	for(jj = max(j-1, 0); jj <= min(j+1, dim-1); jj++) 
	    accumulate_sum(&sum, src[RIDX(ii, jj, dim)]);

    assign_sum_to_pixel(&current_pixel, sum);
    return current_pixel;
}

/******************************************************
 * Your different versions of the smooth kernel go here
 ******************************************************/

typedef struct
{
    int red,green,blue;
}column_sum;

static inline column_sum get_column_sum(pixel* top,pixel* mid,pixel* bot,int j)
{
    column_sum res;

    res.red=top[j].red+mid[j].red+bot[j].red;
    res.green=top[j].green+mid[j].green+bot[j].green;
    res.blue=top[j].blue+mid[j].blue+bot[j].blue;

    return res;
}

char smooth_v4_descr[]="smooth_v4: Column sum reuse";
void smooth_v4(int dim,pixel* src,pixel* dst)
{
    if(dim<=0)
    {
        return;
    }
    if(dim==1)
    {
        dst[0]=src[0];
        return;
    }

    int i,j;
    for(i=1;i<dim-1;i++)
    {
        pixel* top=src+RIDX(i-1,0,dim);
        pixel* mid=top+dim;
        pixel* bot=mid+dim;
        pixel* out=dst+RIDX(i,0,dim);

        column_sum left=get_column_sum(top,mid,bot,0);
        column_sum center=get_column_sum(top,mid,bot,1);

        for(j=1;j<dim-1;j++)
        {
            column_sum right=get_column_sum(top,mid,bot,j+1);

            out[j].red=(left.red+center.red+right.red)/9;
            out[j].green=(left.green+center.green+right.green)/9;
            out[j].blue=(left.blue+center.blue+right.blue)/9;

            left=center;
            center=right;
        }
    }

    for(j=0;j<dim;j++)
    {
        dst[RIDX(0,j,dim)]=avg(dim,0,j,src);
        dst[RIDX(dim-1,j,dim)]=avg(dim,dim-1,j,src);
    }

    for(i=1;i<dim-1;i++)
    {
        dst[RIDX(i,0,dim)]=avg(dim,i,0,src);
        dst[RIDX(i,dim-1,dim)]=avg(dim,i,dim-1,src);
    }
}

char smooth_v3_descr[]="smooth_v3: Sliding window";
void smooth_v3(int dim,pixel* src,pixel* dst)
{
    if(dim<=0)
    {
        return;
    }
    if(dim==1)
    {
        dst[0]=src[0];
        return;
    }

    int i,j,k;
    for(i=1;i<dim-1;i++)
    {
        pixel* top=src+RIDX(i-1,0,dim);
        pixel* mid=top+dim;
        pixel* bot=mid+dim;
        pixel* out=dst+RIDX(i,0,dim);

        int red=0,green=0,blue=0;

        //init window
        for(k=0;k<3;k++)
        {
            red+=top[k].red+mid[k].red+bot[k].red;
            green+=top[k].green+mid[k].green+bot[k].green;
            blue+=top[k].blue+mid[k].blue+bot[k].blue;
        }
        out[1].red=red/9;
        out[1].green=green/9;
        out[1].blue=blue/9;

        //slide
        for(j=2;j<dim-1;j++)
        {
            int left=j-2;
            int right=j+1;

            red-=top[left].red+mid[left].red+bot[left].red;
            green-=top[left].green+mid[left].green+bot[left].green;
            blue-=top[left].blue+mid[left].blue+bot[left].blue;

            red+=top[right].red+mid[right].red+bot[right].red;
            green+=top[right].green+mid[right].green+bot[right].green;
            blue+=top[right].blue+mid[right].blue+bot[right].blue;

            out[j].red=red/9;
            out[j].green=green/9;
            out[j].blue=blue/9;
        }
    }

    for(j=0;j<dim;j++)
    {
        dst[RIDX(0,j,dim)]=avg(dim,0,j,src);
        dst[RIDX(dim-1,j,dim)]=avg(dim,dim-1,j,src);
    }

    for(i=1;i<dim-1;i++)
    {
        dst[RIDX(i,0,dim)]=avg(dim,i,0,src);
        dst[RIDX(i,dim-1,dim)]=avg(dim,i,dim-1,src);
    }
}

static inline pixel avg_interior_unrolled(int dim,int i,int j,pixel* src)
{
    pixel* mid=src+RIDX(i,j,dim);
    pixel* top=mid-dim;
    pixel* bot=mid+dim;

    int red=top[-1].red+top[0].red+top[1].red
           +mid[-1].red+mid[0].red+mid[1].red
           +bot[-1].red+bot[0].red+bot[1].red;

    int green=top[-1].green+top[0].green+top[1].green
             +mid[-1].green+mid[0].green+mid[1].green
             +bot[-1].green+bot[0].green+bot[1].green;

    int blue=top[-1].blue+top[0].blue+top[1].blue
            +mid[-1].blue+mid[0].blue+mid[1].blue
            +bot[-1].blue+bot[0].blue+bot[1].blue;

    pixel result;
    result.red=red/9;
    result.green=green/9;
    result.blue=blue/9;

    return result;
}

char smooth_v2_descr[]="smooth_v2: Unrolled interior computation";
void smooth_v2(int dim,pixel* src,pixel* dst)
{
    if(dim<=0)
        return;

    if(dim==1)
    {
        dst[0]=src[0];
        return;
    }

    int i,j;

    for(i=1;i<dim-1;i++)
    {
        for(j=1;j<dim-1;j++)
        {
            dst[RIDX(i,j,dim)]=avg_interior_unrolled(dim,i,j,src);
        }
    }

    for(j=0;j<dim;j++)
    {
        dst[RIDX(0,j,dim)]=avg(dim,0,j,src);
        dst[RIDX(dim-1,j,dim)]=avg(dim,dim-1,j,src);
    }

    for(i=1;i<dim-1;i++)
    {
        dst[RIDX(i,0,dim)]=avg(dim,i,0,src);
        dst[RIDX(i,dim-1,dim)]=avg(dim,i,dim-1,src);
    }
}

static inline pixel avg_interior(int dim,int i,int j,pixel* src)
{
    int red=0;
    int green=0;
    int blue=0;

    int ii,jj;

    for(ii=i-1;ii<=i+1;ii++)
    {
        for(jj=j-1;jj<=j+1;jj++)
        {
            pixel p=src[RIDX(ii,jj,dim)];

            red+=p.red;
            green+=p.green;
            blue+=p.blue;
        }
    }

    pixel result;

    result.red=(unsigned short)(red/9);
    result.green=(unsigned short)(green/9);
    result.blue=(unsigned short)(blue/9);

    return result;
}

char smooth_v1_descr[]="smooth_v1: Boundary specialization";
void smooth_v1(int dim,pixel* src,pixel* dst)
{
    int i,j;

    if(dim<=0)
    {
        return ;
    }
    if(dim==1)
    {
        dst[0]=src[0];
        return ;
    }

    for(i=1;i<dim-1;i++)
    {
        for(j=1;j<dim-1;j++)
        {
            dst[RIDX(i,j,dim)]=avg_interior(dim,i,j,src);
        }
    }

    for(j=0;j<dim;j++)
    {
        dst[RIDX(0,j,dim)]=avg(dim,0,j,src);

        dst[RIDX(dim-1,j,dim)]=avg(dim,dim-1,j,src);
    }

    for(i=1;i<dim-1;i++)
    {
        dst[RIDX(i,0,dim)]=avg(dim,i,0,src);

        dst[RIDX(i,dim-1,dim)]=avg(dim,i,dim-1,src);
    }
}

/*
 * naive_smooth - The naive baseline version of smooth 
 */
char naive_smooth_descr[] = "naive_smooth: Naive baseline implementation";
void naive_smooth(int dim, pixel *src, pixel *dst) 
{
    int i, j;

    for (i = 0; i < dim; i++)
	for (j = 0; j < dim; j++)
	    dst[RIDX(i, j, dim)] = avg(dim, i, j, src);
}

/*
 * smooth - Your current working version of smooth. 
 * IMPORTANT: This is the version you will be graded on
 */
char smooth_descr[] = "smooth: Current working version";
void smooth(int dim, pixel *src, pixel *dst) 
{
    naive_smooth(dim, src, dst);
}


/********************************************************************* 
 * register_smooth_functions - Register all of your different versions
 *     of the smooth kernel with the driver by calling the
 *     add_smooth_function() for each test function.  When you run the
 *     driver program, it will test and report the performance of each
 *     registered test function.  
 *********************************************************************/

void register_smooth_functions() {
    add_smooth_function(&smooth, smooth_descr);
    add_smooth_function(&naive_smooth, naive_smooth_descr);
    /* ... Register additional test functions here */
    add_smooth_function(&smooth_v1, smooth_v1_descr);
    add_smooth_function(&smooth_v2,smooth_v2_descr);
    add_smooth_function(&smooth_v3,smooth_v3_descr); 
    add_smooth_function(&smooth_v4,smooth_v4_descr);
}