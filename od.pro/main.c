#include <stdio.h>
#include <stdlib.h>

#define MAX_KAYIT 256             // bu sabit metin dosyasının sınırıdır.

typedef struct {                         //typedef ile struct tanımlayaraj hem okunurluğu artırıyoruzhemde karmaşa azalmış oluyor
    int a1,b1,a2,b2,a3,b3,x;            //hemde karmaşa azalmış oluyor.
    int gecerli_mi;
} OgrenciNo;


int numara_gecerli_mi(OgrenciNo*);       //kod satırların en anltındaki fonksiyon burda bildiriliyor.

int main(){

    FILE *fptr_i = fopen("girisler.txt", "r"); //dosya pointeri tanımlanyor
    if(fptr_i == NULL){                                                                           //ve dosya açılıyor.
        printf("Dosya okuma islemi basarisiz.\n"); //dosya durumu kontrol ediliyor
        return 1;
    }
    FILE *fptr_o = fopen("gecersiz.txt", "w");
    if(fptr_o == NULL){                                             //burada da yukardaki işlem yapılıyor.
        printf("Dosya yazma islemi basarisiz.\n");
        fclose(fptr_i);
        return 1;
    }

    OgrenciNo kayitlar[MAX_KAYIT];                 // ogrencileri bir dizide tutuyoruz
    int sayac = 0;
    int gecersiz_sayac = 0;

    printf("Dosya Okuma islemi basarili.\n");
    while(sayac<MAX_KAYIT && fscanf(fptr_i, "%1d%1d%1d%1d%1d%1d-%1d",&kayitlar[sayac].a1, &kayitlar[sayac].b1,
                                                                     &kayitlar[sayac].a2, &kayitlar[sayac].b2,
                                                                     &kayitlar[sayac].a3, &kayitlar[sayac].b3,
                                                                     &kayitlar[sayac].x) == 7)
    {

    // yukarıda sayac<max kayıt derken satrıda taşmayı onledik
    // sonrasında fscanf ile okuma yaparken a1,b1...x e kadar başarılı okuma sayısı 7 olduğu sürece aşağıdaki kod çalışacak
    // fazla veya eksik haneli numara girşinde çalışmasını önlemiş olduk

        OgrenciNo *kayit_ptr = &kayitlar[sayac];             // numaralara erişmek için pointer kullandık
        kayit_ptr->gecerli_mi = numara_gecerli_mi(kayit_ptr);   // OgrenciNo daki gecerli bayrağına 1 veya 0 atayacağız

        if(!(kayit_ptr->gecerli_mi)){                             // geçerli değilse
            fprintf(fptr_o, "%d%d%d%d%d%d-%d\n",
                    kayit_ptr->a1, kayit_ptr->b1, kayit_ptr->a2, kayit_ptr->b2,
                    kayit_ptr->a3, kayit_ptr->b3, kayit_ptr->x);
            gecersiz_sayac++;

        }
        sayac++;
    }

    printf("Toplam %d numara tarandi.\n", sayac);
    printf("Gecersiz %d numara gecersiz.txt dosyasina aktarildi.\n", gecersiz_sayac);

    fclose(fptr_i);
    fclose(fptr_o);



}
//OgrenciNo türünde bir pointer değişkeni ya da o türde adres alan bir fonk. tanımlandı.
int numara_gecerli_mi(OgrenciNo *k){

    // Numara geçerli ise 1 döndürecek

    int c1 = k->a1+k->b1;
    int c2 = abs(k->a2-k->b2);
    int c3 = k->a3 * k->b3;
    return ((c1+c2+c3) % 10) == k->x;
}




