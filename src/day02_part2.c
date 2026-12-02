#include <stdio.h>
#include <stdlib.h>

unsigned int max_distance(const char *s) {
    char rainbow[] = "rvbgyo";
    const size_t indices[] = {
        ['r'] = 0, ['o'] = 1, ['y'] = 2,
        ['g'] = 3, ['b'] = 4, ['v'] = 5
    };

    unsigned letter_dict[] = {
        ['r'] = 0, ['o'] = 0, ['y'] = 0,
        ['g'] = 0, ['b'] = 0, ['v'] = 0
    };

    char *pch = s;
    for ( ; *pch; pch++) {
        letter_dict[*pch]++;
    }

    unsigned int res = 0;
    char c = 'r';
    for (pch = rainbow; *pch; pch++) {
        if (letter_dict[*pch] != 0) {
            if (c == 'r') {
                if (*pch == 'r') {
                    res += 6 * letter_dict['r'];
                } else {
                    res += indices[*pch] + 6 * (letter_dict[*pch] - 1);
                }
            } else {
                res += 6 - indices[c] + indices[*pch] + 6 * (letter_dict[*pch] - 1);
            }

            c = *pch;
        }
    }

    return res;
}

int main(void) {
    char s[] = "obovrbrrorbybvborbybobrrbyoryyorbboyrybyyryvbyvoryyboyrbrvoobyrbroryoyobvvyooybbyvorvryvroororoooobbyvyryvboryyvbyvvorrbbryobooovvvyrvbobryyvbrobrrybbryrovbvoorooyrrborbrobrrbyvrryyrooborvrvrvrrrbryroybbrybyorbvyrrrybybrroyborryoyrboobbyybbyyvooryrrbvvborybyrororovyvvroyboybvovovvbrvvvoybbrrryoryrbyrbroboyorboyvvyrvbrvyrorryoovyrbrrobrrooobybbbbbbyoyorryrrovbyybbbyroobbyryroorvbvrrbboyyyrvbobybvybyyrrorbyyyyboyyybvryvoobvybovobrrrovbovrvoyrvvbyobbyorbbrybbyryyvovobororyrvyrrroyyvbyyorrrrrbyyryyoovvrrovobovoyyrobboyobybvryybyybyrbovooyyvrrrbrrybooybrvyyoryyoroyybvyvorvvbyyoyvovbbyrvbovrbyvoyrvbvvooyoryyrrbbbyobovrvvyoyrrbyyrvvbybvyobovbyyvorobrybbrorrbbbrvorvoyyybryrrrrbrobyyyrbbryvvobbbvybvvbrrbbrrrorrvyrbbrrbrrrbvbvbrbbbyvrorvoyovroyyryyvbbyybvoyybbyrobyobrbvbyybyyryrvbyrbrbrbyorybyyorryybrrbrbvyyvbbvyybvyoobyrvbovborbbyoybrrvyyvbyvrborvrbbbryvyryyoyvrvyrvyyrrybrorovovbvvvobooyvrvbyyoyrybrrobbvybvvvbryobboyrbrbyoyvvvboybrbrbbobybyyrbroyvbyvovrvbvbooovovbryobovrrryoryrybrybbvrvyrbvybrbrobobbyovrbbrrbbbryyorrbbvbyyorvvrrbbbborbovvrovvorooorro";
    /*
    char s1[] = "rvvvbg";
    char s2[] = "groovyyoyo";
    char s3[] = "roygbvroygbvroygbv";
    */

    printf("Max Distance of s: %u\n", max_distance(s));

    return EXIT_SUCCESS;
}
