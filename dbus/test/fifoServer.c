/* Filename: fifoserver.c */
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <getopt.h>
void help()
{
        printf("Usage: fifoServer -f <FIFO file name>\n");
        printf("Example: fifoServer -f testfifo\n");

}
int main(int argc, char *argv[]) {
   int opt;
   char *fifoname=NULL;
   if(argc < 2)
   {
           help();
           return 1;
   }
   while((opt = getopt(argc, argv, "f:")) != -1)
   {
        switch(opt)
        {
            case 'f':
                printf("filename: %s\n", optarg);
                fifoname = optarg;
                printf("fifoname: %s\n", fifoname);
                break;
            /*case ':':
                printf("option needs a value\n");
                break; */
            case '?':
                if(optopt == 'f')
                        printf("Option -%c requires an argument.\n", optopt);
                else if (isprint (optopt))
                        fprintf (stderr, "Unknown option `-%c'.\n", optopt);
                help();
                return 1;
	    default:
		break;

        }
   }

   int fd;
   char readbuf[80];
   char end[]="quit";
   char play[] ="play";
   int to_end,to_play;
   int read_bytes;
   
   /* Create the FIFO if it does not exist */
   mknod(fifoname, 0640, 0);
   while(1) {
      fd = open(fifoname, O_RDONLY);
      read_bytes = read(fd, readbuf, sizeof(readbuf));
      readbuf[read_bytes] = '\0';
      size_t length = strlen(readbuf);
      
      if((length > 0) && (readbuf[length-1] == '\n'))
      {
        readbuf[length-1] ='\0';
      }

      printf("Received string: \"%s\" and length is %d\n", readbuf, (int)strlen(readbuf));
      to_play = strcmp(readbuf,play);
      
      if(to_play == 0){
	      system("/usr/sbin/aplay /etc/Ding_Ding.wav");
      }

      to_end = strcmp(readbuf,end);
      if (to_end == 0) {
         close(fd);
         break;
      }
   }
   return 0;
}
