#include<ESP8266WiFi.h>//include library

WiFiClient client; //define as clint clint as an object 

WiFiServer server(80); //cammunicate with the port

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600); //serial begin

  WiFi.begin("Galaxy M317F44","123456789"); //give name of hospot and password 
  while(WiFi.status()!=WL_CONNECTED) //cantinue loop until wifi is not connected to hospot 
  {
    Serial.print("--");
    delay(200);
  }
  Serial.println();
  Serial.println("Node mcu is connected");
  Serial.print(WiFi.localIP());
  server.begin();  //have to begin the server 

}

void loop() {
  // put your main code here, to run repeatedly:
  client=server.available();
  if(client==1){
      String request=client.readStringUntil('\n');//read string until we didnt get \n and store in request variable
      Serial.println(request); //request will be printed 
    //  Serial.println("hii");
  }


}
