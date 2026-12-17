#include <stdio.h>
#include <string.h>

int sherlockAndAnagrams(char *s) {
    int n = strlen(s);
    int freq[100][100][26] = {0};
    int count = 0;
    for(int i = 0; i < n; i++) {
        int temp[26] = {0};
        for(int j = i; j < n; j++) {
            temp[s[j] - 'a']++;
            for(int k = 0; k < 26; k++) {
                freq[i][j][k] = temp[k];
            }
        }
    }
    for(int i = 0; i < n; i++) {
        for(int j = i; j < n; j++) {
            int len = j - i;
            for(int k = i + 1; k + len < n; k++) {
                int flag = 1;
                for(int c = 0; c < 26; c++) {
                    if(freq[i][j][c] != freq[k][k + len][c]) {
                        flag = 0;
                        break;
                    }
                }
                if(flag == 1) {
                    count++;
                }
            }
        }
    }
    return count;
}

int main() {
    int q;
    scanf("%d", &q);
    char s[101];
    for(int i = 0; i < q; i++) {
        scanf("%100s", s);
        printf("%d\n", sherlockAndAnagrams(s));
    }
    return 0;
}
