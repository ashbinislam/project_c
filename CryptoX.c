#include <stdio.h>
#include <string.h>

void make_lps(char pat[], int m, int lps[]) {
    int len = 0;
    lps[0] = 0;
    int i = 1;
    while (i < m) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

int kmp(char txt[], char pat[]) {
    int n = strlen(txt);
    int m = strlen(pat);
    int lps[m];
    make_lps(pat, m, lps);

    int i = 0, j = 0, cnt = 0;
    while (i < n) {
        if (pat[j] == txt[i]) {
            j++;
            i++;
        }
        if (j == m) {
            cnt++;
            j = lps[j - 1];
        } else if (i < n && pat[j] != txt[i]) {
            if (j != 0)
                j = lps[j - 1];
            else
                i = i + 1;
        }
    }
    return cnt;
}

void search_word(char fn[], char pat[]) {
    FILE *fp = fopen(fn, "r");
    if (fp == NULL) {
        printf("\nFile not found!\n");
        return;
    }

    char txt[10000];
    int i = 0;
    char ch;
    while ((ch = fgetc(fp)) != EOF && i < 9999) {
        txt[i++] = ch;
    }
    txt[i] = '\0';
    fclose(fp);

    int res = kmp(txt, pat);
    if (res > 0)
        printf("\nWord found %d times! File needs encryption.\n", res);
    else
        printf("\nWord not found in file.\n");
}

void crypt(char in[], char out[], int k) {
    FILE *f1 = fopen(in, "r");
    FILE *f2 = fopen(out, "w");

    if (f1 == NULL || f2 == NULL) {
        printf("\nFile error!\n");
        if (f1) fclose(f1);
        return;
    }

    char ch;
    while ((ch = fgetc(f1)) != EOF) {
        fputc(ch ^ k, f2);
    }

    printf("\nDone! Saved in %s\n", out);
    fclose(f1);
    fclose(f2);
}

int main() {
    int op, k;
    char f1[50], f2[50], pat[50];

    while (1) {
        printf("\n    CryptoX     \n");
        printf("1. Search Word (KMP)\n");
        printf("2. Encrypt File\n");
        printf("3. Decrypt File\n");
        printf("4. Exit\n");
        printf("Choice: ");
        scanf("%d", &op);

        if (op == 4) break;

        if (op == 1) {
            printf("File name: ");
            scanf("%s", f1);
            printf("Word to search: ");
            scanf("%s", pat);
            search_word(f1, pat);
        } 
        else if (op == 2 || op == 3) {
            printf("Input file: ");
            scanf("%s", f1);
            printf("Output file: ");
            scanf("%s", f2);
            printf("Secret key (number): ");
            scanf("%d", &k);
            crypt(f1, f2, k);
        } 
        else {
            printf("Wrong choice!\n");
        }
    }
    return 0;
}