#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <netinet/in.h>

static int write_all(int file_descriptor,const char* buffer,size_t len);
char* content_type(char* file_name);

int main(void)
{
 int server=socket(AF_INET,SOCK_STREAM,0);

 if(server < 0)
 {
  perror("socket");
  exit(1);
 }

 struct sockaddr_in address;
 memset(&address,0,sizeof(address));
 address.sin_family=AF_INET;
 address.sin_addr.s_addr=INADDR_ANY;
 address.sin_port=htons(8080);

 int yes=1;
 setsockopt(server,SOL_SOCKET,SO_REUSEADDR,&yes,sizeof(yes));

 if(bind(server,(struct sockaddr*)&address,sizeof(address)) < 0)
 {
  perror("bind");
  exit(1);
 }

 if(listen(server,10) < 0)
 {
  perror("listen");
  exit(1);
 }

 printf("listening on port 8080\n");

 while(1)
 {
  int client=accept(server,NULL,NULL);

  if(client < 0)
  {
   perror("accept");
   exit(1);
  }

  printf("client file descriptor %d\n",client);

  char request[4096];
  ssize_t n=read(client,request,sizeof(request)-1);

  if(n <= 0)
  {
   close(client);
   continue;
  }

  request[n]='\0';

  char method[8];
  char path[256];

  if(sscanf(request,"%7s %255s",method,path) != 2)
  {
   close(client);
   continue;
  }

  printf("Method: %s\n",method);
  printf("Path: %s\n",path);

  if(strstr(path,"..") != NULL)
  {
   char* response="HTTP/1.0 404 Not Found\r\nContent-Type:text/html\r\nConnection: close\r\n\r\n<h1>404 Eror</h1>\n";
   write(client,response,strlen(response));
   close(client);
   continue;
  }

  const char* relative=path;

  if(relative[0] == '/')
  {
   relative++;
  }

  if(relative[0] == '\0')
  {
   relative="index.html";
  }

  if(relative[0] == '/')
  {
   char* response="HTTP/1.0 404 Not Found\r\nContent-Type:text/html\r\nConnection: close\r\n\r\n<h1>404 Eror</h1>\n";
   write(client,response,strlen(response));
   close(client);
   continue;
  }

  char file_name[512];
  snprintf(file_name,sizeof(file_name),"%s",relative);

  struct stat info;
  int file=-1;

  if(stat(file_name,&info) < 0 || !S_ISREG(info.st_mode) || (file=open(file_name,O_RDONLY)) < 0)
  {
   char* response="HTTP/1.0 404 Not Found\r\nContent-Type:text/html\r\nConnection: close\r\n\r\n<h1>404 Eror</h1>\n";
   write(client,response,strlen(response));
   close(client);
   continue;
  }

  char header[256];
  int length=snprintf(header,sizeof(header),"HTTP/1.0 200 OK\r\nContent-Type:%s\r\nContent-Length:%ld\r\nConnection: close\r\n\r\n",content_type(file_name),(long)info.st_size);
  write_all(client,header,(size_t)length);

  char buffer[4096];
  ssize_t count;

  while((count=read(file,buffer,sizeof(buffer))) > 0)
  {
   if(write_all(client,buffer,(size_t)count) < 0) break;
  }

  close(file);
  close(client);
 }
 close(server);
 return 0;
}

static int write_all(int file_descriptor,const char* buffer,size_t len)
{
 while(len > 0)
 {
  ssize_t w=write(file_descriptor,buffer,len);

  if(w <= 0)
  {
   return -1;
  }

  buffer+=w;
  len-=(size_t)w;
 }
 return 0;
}

char* content_type(char* file_name)
{
 char* dot=strrchr(file_name,'.');

 if(dot == NULL)
 {
  return "text/plain";
 }
 else if(strcmp(dot,".html") == 0 || strcmp(dot,".htm") == 0)
 {
  return "text/html";
 }
 else if(strcmp(dot,".css") == 0)
 {
  return "text/css";
 }
 else if(strcmp(dot,".js") == 0)
 {
  return "application/javascript";
 }
 else if(strcmp(dot,".png") == 0)
 {
  return "image/png";
 }
 else if(strcmp(dot,".jpg") == 0 || strcmp(dot,".jpeg") == 0)
 {
  return "image/jpeg";
 }
 else if(strcmp(dot,".gif") == 0)
 {
  return "image/gif";
 }
 else if(strcmp(dot,".svg") == 0)
 {
  return "image/svg+xml";
 }
 else if(strcmp(dot,".ico") == 0)
 {
  return "image/x-icon";
 }

 return "text/plain";
}
