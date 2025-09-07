#include"stdio.h"
#include"stdlib.h"
#include"time.h"

#define n 30000000

void merge(int *a, int l, int m, int h)
{
	int i, j, k;
	i = l;
	j = m+1;
	k = l;
	int * b;
	b = (int *)malloc(sizeof(int)* h+1);
	while(i <=m && j <= h)
	{
		if(a[i]<=a[j] )
			b[k++] = a[i++];
		else
			b[k++] = a[j++];
	}
	if(i<=m)
	{
		do
		{
			b[k++] = a[i++];
		}while(i<=m);
	}
	if(j <= h)
	{
		do
		{
			b[k++] = a[j++];
		}while(j <= h);
	}
	for(i = l; i<=h; i++)
		a[i] = b[i];
	free(b);
}
void mergesort(int * A, int l, int h)
{
	if(l < h)
	{
		int m = l+ (h-l) / 2;
		mergesort(A, l, m);
		mergesort(A, m+1, h);
		merge(A, l, m, h);
	}
}
int main()
{
	int i, j,x, flag = 0;
	int *A;
	FILE *f, *f2, *f3;
	clock_t start, end;
	start = clock();
	f = fopen("input.txt", "w");
	for(i = 0; i < n; i++)
	{
	 x = rand() % n;
	 fprintf(f, "%d ", x);
	}
	fclose(f);
	int half = n/2;
	A = (int *)malloc(sizeof(int)* half);
	f = fopen("input.txt", "r");
	for(i = 0; i < half; i++)
	{
		fscanf(f, "%d", &x);
		A[i] = x;
	}
	mergesort(A,0, half -1);
	f2 = fopen("output1.txt", "w");
	for(i = 0; i < half; i++)
	{
		fprintf(f2, "%d ", A[i]);
	}
	fclose(f2);
	free(A);
	half = (n-(n/2));
	A = (int*)malloc(sizeof(int)*half);
	for(i = 0; i < half; i++)
	{
		fscanf(f, "%d ", &x);
		A[i] = x;
	}
	fclose(f);
	mergesort(A,0, half- 1);
	f2 = fopen("output2.txt", "w");
	for(i = 0; i < half; i++)
	{
		fprintf(f2, "%d ", A[i]);
	}
	fclose(f2);
	f = fopen("output1.txt", "r");	
	f2 = fopen("output2.txt", "r");	
	f3 = fopen("output.txt", "w");	
	fscanf(f, "%d ", &i);
	fscanf(f2, "%d ", &j);
	do
	{
		if(i <= j)
		{
			fprintf(f3, "%d ", i);
			fscanf(f, "%d ", &i);
		}	
		else
		{
			fprintf(f3, "%d ", j);
			fscanf(f2, "%d ", &j);
		}
	}while(!feof(f) && !feof(f2));
	if(feof(f) && feof(f2))
	{	
		if(i <= j)
		{
			fprintf(f3, "%d ", i);
			fprintf(f3, "%d ", j);
		}
		else
		{
			fprintf(f3, "%d ", j);
			fprintf(f3, "%d ", i);
		}
	}	
	else if(feof(f) && !feof(f2))
	{
		flag = 0;
		do{
			if(i <= j)
			{
			fprintf(f3, "%d ", i);
			flag = 1;
			break;
			}
			else
			fprintf(f3, "%d ", j);
			fscanf(f2, "%d ", &j);
		}while(!feof(f2));
		if(flag)
		{
			do
			{fprintf(f3, "%d ", j);
			fscanf(f2, "%d ", &j);
			}while(!feof(f2));
		fprintf(f3, "%d ", j);
		}	
		else
		{
			if(i < j)
			{
				fprintf(f3, "%d ", i);
				fprintf(f3, "%d ", j);
			}
			else
			{
				fprintf(f3, "%d ", j);
				fprintf(f3, "%d ", i);
			}	
		}
	}
	else
	{
		flag = 0;
		do{
			if(j <= i)
			{
			fprintf(f3, "%d ", j);
			flag = 1;
			break;
			}
			else
			fprintf(f3, "%d ", i);
			fscanf(f, "%d ", &i);
		}while(!feof(f));
		if(flag)
		{
			do
			{fprintf(f3, "%d ", i);
				fscanf(f, "%d ", &i);
			}while(!feof(f));
		fprintf(f3, "%d ", i);
		}	
		else
		{
			if(i < j)
			{
				fprintf(f3, "%d ", i);
				fprintf(f3, "%d ", j);
			}
			else
			{
				fprintf(f3, "%d ", j);
				fprintf(f3, "%d ", i);
			}	
		}
	}
	end = clock();
	printf("%.3lf\n",  ((double) (end - start)) / CLOCKS_PER_SEC);
	fclose(f);
	fclose(f2);
	fclose(f3);
	free(A);
}
