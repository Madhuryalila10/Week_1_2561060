#include<stdio.h>
#include<conio.h>
struct Product
{
  int id;
  char name[50];
  int qty[10];
  float price;
  float total;
};
void clearBuffer()
{
  char c;
  while((c = getchar()) != '\n' && c !=EOF);
}
int main()
{
  struct Product p[5];
  FILE *fp;
  int i,searchId,found=0;
  float grandTotal=0;

  printf("Enter the details of % products:\n");

  for(i=0;i<5;i++)
  {
    printf("\nProduct %d\n",i+1);

    printf("Enter Product ID: ");
    scanf("%d",&p[i].id);
    clearBuffer();

    printf("Enter Product Name: ");
    scanf(" %s",p[i].name);

    printf("Enter Quantity: ");
    scanf(" %s",&p[i].qty);

    printf("Enter Price: ");
    scanf("%d",&p[i].price);
    clearBuffer();

    p[i].total=p[i].price;
  }

  fp=fopen("products.txt","w");

  for(i=0;i<5;i++)
  {
    fprintf(fp,"%d %s %d %.2f %.2f\n",
	p[i].id,  p[i].name,  p[i].qty,  p[i].price,  p[i].total);
  }
  fclose(fp);

  fp=fopen("products.txt","r");

  printf("\n==========================================\n");
  printf("              FALORA FRESH MARKET           \n");
  printf("============================================\n");
  printf("PRODUCT ID    NAME       QTY   PRICE    TOTAL\n");
  printf("---------------------------------------------\n");

  while(fscanf(fp,"%d %s %f %f",&p[0].id, p[0].name, &p[0].qty, &p[0].price, &p[0].total)  !=EOF)
  {
     printf("%d-12d %d-8s %-5d %-6.2f %-7.2f\n",p[0].id, p[0].name, p[0].qty, p[0].price, p[0].total);

     grandTotal += p[0].total;
  }

  printf("---------------------------------------------\n");
  printf("Grand Total=%.2f\n",grandTotal);
  printf("=============================================\n");
  printf("              THANK YOU - VISIT AGAIN        \n");
  printf("=============================================\n");

  fclose(fp);

  printf("\nEnter Product ID to search: ");
  scanf("%d",&searchId);

  fp=fopen("product.txt","r");

  while(fscanf(fp,"%d %s %f %f",&p[0].id, p[0].name, &p[0].qty, &p[0].price, &p[0].total) != EOF)
  {
    if(p[0].id == searchId)
    {
      printf("\n------------Product Found----------\n");
      printf("Product ID   : %d\n", p[0].id);
      printf("Name         : %s\n", p[0].name);
      printf("Quantity     : %d\n", p[0].qty);
      printf("Price        : %.2f\n", p[0].price);
      printf("Total Price  : %.2f\n", p[0].total);
      printf("-------------------------------------\n");

      found=1;
      break;
    }
  }

  fclose(fp);

  if(!found)
     printf("\nProduct Not Found.\n");

  return 0;
}