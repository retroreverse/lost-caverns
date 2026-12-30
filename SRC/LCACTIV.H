/* DO NOT PUBLISH OR COMMIT: makes the activation code that ACTCOD is compared with.
   Included by LCUTIL.C. */

void make_actcode(void)
{
     char key[36]={
          3, 5, 4, 4, 1, 0, 7, 6, 2, 2, 6, 7,
          4, 3, 5, 2, 3, 7, 6, 3, 3, 6, 4, 6,
          4, 4, 6, 0, 4, 0, 2, 4, 5, 2, 0, 0
     };
     char code[9];

     code[0]=(((bturno[key[0]]*bturno[key[1]])*key[2])+bturno[key[3]])%26+'A';
     code[1]=((bturno[key[4]]*key[5])+(bturno[key[6]]*key[7])+(bturno[key[8]]*key[9]))%26+'A';
     code[2]=((bturno[key[10]]*key[11])+(bturno[key[12]]*bturno[key[13]])+key[14])%26+'A';
     code[3]=(bturno[key[15]]+bturno[key[16]]+bturno[key[17]]+(bturno[key[18]]*key[19]))%26+'A';
     code[4]=(bturno[key[20]]+(bturno[key[21]]*key[22])+bturno[key[23]])%26+'A';
     code[5]=((bturno[key[24]]*key[25])+bturno[key[26]]+key[27])%26+'A';
     code[6]=(bturno[key[28]]*bturno[key[29]])%26+'A';
     code[7]=(bturno[key[30]]+(bturno[key[31]]*bturno[key[32]]))%26+'A';
     code[8]=0;
     strcpy(actcode,code);
}
