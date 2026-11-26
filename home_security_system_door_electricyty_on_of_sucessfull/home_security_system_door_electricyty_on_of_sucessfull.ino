#include<ESP8266WiFi.h>//include library

#define Door D1 
#define Electricity D2
#define Bulb1 D3
#define Bulb2 D5
WiFiClient client; //define as clint clint as an object 

WiFiServer server(80); //cammunicate with the port
#include<BlynkSimpleEsp8266.h>
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600); //serial begin
  pinMode(Door,OUTPUT);
  pinMode(Electricity,OUTPUT);
  pinMode(Bulb1,OUTPUT);
  pinMode(Bulb2,OUTPUT);
  WiFi.softAP("Node MCU","Multi@975"); //give name of hospot and password 
 
  Serial.println();
  Serial.println("Node mcu is started");
  Serial.print(WiFi.softAPIP());
  server.begin();  //have to begin the server 

}

void loop() {
  // put your main code here, to run repeatedly:
  client=server.available();
  if(client==1){
      String request=client.readStringUntil('\n');//read string until we didnt get \n and store in request variable
      //Serial.println(request); //request will be printed 
      request.trim();
      delay(200);
      //door on off 
      if(request=="GET /DoorOn HTTP/1.1"){
        digitalWrite(Door,HIGH);
       Serial.write("1");
      }
      if(request=="GET /DoorOff HTTP/1.1"){
        digitalWrite(Door,LOW);
       Serial.write("2");
      }
      //elctric power on or cut 
       if(request=="GET /PowerOn HTTP/1.1"){
        digitalWrite(Electricity,HIGH);
        Serial.write("3");
      }
      if(request=="GET /PowerOff HTTP/1.1"){
        digitalWrite(Electricity,LOW);
        Serial.write("4");
      }
      if(request=="GET /Bulb1On HTTP/1.1"){
        digitalWrite(Bulb1,HIGH);
        
      }
      if(request=="GET /Bulb1Off HTTP/1.1"){
        digitalWrite( Bulb1,LOW);
      
      }
       if(request=="GET /Bulb2On HTTP/1.1"){
        digitalWrite(Bulb2,HIGH);

      }
      if(request=="GET /Bulb2Off HTTP/1.1"){
        digitalWrite(Bulb2,LOW);
      
      }
    
  }
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type : text/html");
  client.println("");
  //we should writed aboue three line 
  
  client.println("<!DOCTYPE HTML>");
  client.println("<html>");
  client.println("<head>");
  client.println("<title>");
  client.println("Security System");
  client.println("</title>");
  client.println("</head>");
  client.println("<body>");
  client.println("<h1>Welcome To Security System with Automation<\h1>");
  client.println("<br> <a href=\"/DoorOn\"\"><buttton>Door Open</buttton></a></br><br>");
  client.println(" <a href=\"/DoorOff\"\"><buttton>Door Close</buttton></a></br>");
  client.println("<br> <br>");

  client.println("<a href=\"/PowerOn\"\"><buttton>Electricity Power On</buttton></a></br><br>");
  client.println("<a href=\"/PowerOff\"\"><buttton>Electricity Power Cut</buttton></a></br>");
  client.println("<br> <br>");

  client.println(" <a href=\"/Bulb1On\"\"><buttton>Bulb 1 On </buttton></a></br><br>");
  client.println(" <a href=\"/Bulb1Off\"\"><buttton>Bulb 1 Off </buttton></a></br>");
  client.println("<br> <br>");
 
  client.println(" <a href=\"/Bulb2On\"\"><buttton>Bulb 2 on</buttton></a></br><br>");
  client.println(" <a href=\"/Bulb2Off\"\"><buttton>Bulb 2 Off</buttton></a></br>");
  client.println("<br> <br>");
  client.println("</body>");
  client.println("</html>");
  



}
