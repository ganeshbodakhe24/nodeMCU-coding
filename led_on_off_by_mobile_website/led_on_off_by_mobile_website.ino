#include<ESP8266WiFi.h>//include library

#define led D5
WiFiClient client; //define as clint clint as an object 

WiFiServer server(80); //cammunicate with the port
#include<BlynkSimpleEsp8266.h>
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600); //serial begin
  pinMode(led,OUTPUT);
  WiFi.softAP("Galaxy M317F44","123456789"); //give name of hospot and password 
 
  Serial.println();
  Serial.println("Node mcu is connected");
  Serial.print(WiFi.softAPIP());
  server.begin();  //have to begin the server 

}

void loop() {
  // put your main code here, to run repeatedly:
  client=server.available();
  if(client==1){
      String request=client.readStringUntil('\n');//read string until we didnt get \n and store in request variable
      Serial.println(request); //request will be printed 
      request.trim();
      delay(200);
      if(request=="GET /ledon HTTP/1.1"){
        digitalWrite(led,HIGH);
      }
      if(request=="GET /ledoff HTTP/1.1"){
        digitalWrite(led,LOW);
      }
    //  Serial.println("hii");
  }


}
