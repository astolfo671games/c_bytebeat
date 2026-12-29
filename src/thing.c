#include "func.h"

/*render bytebeat code into unsigned 8-bit .wav file*/
int main(){
FILE* header = fopen("../header.wav", "w+b");
FILE* config = fopen("../config.txt", "r+t");

//uint32_t samplerate[2], length;
SongInfo *song_info = calloc(1, sizeof(SongInfo));

if(!get_config_str(config, song_info)) return 1;

fwrite(HEADER_DEFAULT, HEADER_LEN, 1, header);
fseek(header, SR_OFFSET, SEEK_SET);
fwrite(&song_info -> srate, sizeof(int32_t), 2, header);
fseek(header, HEADER_LEN, SEEK_SET);

for(int64_t t = song_info -> start; t < song_info -> end + song_info -> start; t++){
/*bytebeat goes here lol*/
uint8_t u =
((t*((298749>>20-10*(t/10000%3|0)&1023)+1536)*((298620>>(5>>(t/625>>8&3^3)&3)*10&1023)+1536)/2359296&128)/3|0)+(t/5000|0?(t*(t/25000|0?((298749>>20-10*((t/5000+3)/2%3|0)&1023)+1536)*((298620>>(5>>(t/625>>8&3^3)&3)*10&1023)+1536):3336192)/2359296&128)/6|0:0)+(t/625>>10?(t*((298620>>(5>>(t/625>>8&3^3)&3)*10&1023)+1536)/6144&128)/3|0:0)+(t/625>>11?(t*((298749>>20-10*(t/1250%3|0)&1023)+1536)*((298620>>(5>>(t/625>>8&3^3)&3)*10&1023)+1536)/150994944&1)*(640-(4*t/625&480))/15|0:0)+(t/1875>>10?((t/~(t%97)&1)*(64-(63-(2*t/(t/640000+2&4?1250:625)&63)^31))*2/5|0):0)+(t/625>>12?(65536/-~(128*t/625&(4095+(t/625+2048&4096)))&64)+(t/5000&(4+(t/640000+2&4))?(((t*33/500|0)/~((t*33/500|0)%97)&1)*(64-(2*t/(t/640000+2&4?1250:625)&63))*3/5|0):0):0)
;fwrite(&u, 1, 1, header);
}
puts("Bytebeat compiled successfully!");
free(song_info);
return 0;
}
