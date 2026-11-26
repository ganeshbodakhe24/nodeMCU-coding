void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(Serial.available()>0){
    char request=Serial.read();
    Serial.print(request);
    request.trim();
      delay(200);
      //door on off 
      if(request=="GET /DoorOn HTTP/1.1"){
         digitalWrite(Power,HIGH);//electric power is ff (power cut)
        Lock.write(0);//door unlocked first
         delay(1000);
         Door.write(130);//then poened the door
         delay(100);
      }
      if(request=="GET /DoorOff HTTP/1.1"){
         Door.write(0);//door is closed first
         delay(1000);
         Lock.write(90);//then door lock 
         delay(100);
      }
      //elctric power on or cut 
       if(request=="GET /PowerOn HTTP/1.1"){
        digitalWrite(Power,OUTPUT);//electric power is ff (power cut)
      }
      if(request=="GET /PowerOff HTTP/1.1"){
         digitalWrite(Power,LOW);//electric power is ff (power cut)
      }
    
  }
  
}
