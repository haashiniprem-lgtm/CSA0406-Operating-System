#include<stdio.h>
int main(){
	FILE *f1,*f2;
	char fname1[15],fname2[15],c;
	printf("\n Enter the existing source file name:");
	scanf("%s",fname1);
	printf("\n Enter designation file name:");
	scanf("%s",fname2);
	f1= fopen(fname1,"r");
	if(f1==NULL)
	{
		printf("No such file exist");
	}
	else
	{
		f2=fopen(fname2,"w");
		if (f2==NULL)
		{
			printf("Not possible to create a file");
		}
		else
		{
			c=fgetc(f1);
			while (c!=EOF)
			{
				fputc(c,f2);
				c=fgetc(f1);
			}
			printf("\n The content are copied");
			fclose(f1);
			fclose(f2);
			return 0;
		}
	}
}
