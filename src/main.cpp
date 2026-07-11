#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);
String page()
{
  String html = "<!DOCTYPE html>\n";
  html += "<html lang=\"en\">\n";
  html += "<head>\n";
  html += "<meta charset=\"UTF-8\">\n";
  html += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n";
  html += "<title>Racey's ESP32 Website </title>\n";
  html += "<style>\n";
  html += "body { font-family: Arial, sans-serif; margin: 0; padding: 20px; background-color: #F4F7F6; text-align: center; }\n";
  html += ".container { max-width: 500px; margin: 50px auto; background: white; padding: 30px; border-radius: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1); }\n";
  html += " h1 { color: #ff6600; }\n";
  html += " p { font-size: 18px; color: #0b0909; }\n";
  html += " .status { font-weight: bold; color: #2881a7; }\n";
  html += "</style>\n";
  html += "</head>\n";
  html += "<body>\n";
  html += "<div class=\"container\">\n";
  html += "<h1>Hello User!</h1>\n";
  html += "<p>Welcome to Racey's web page hosted on the ESP32.</p>\n";
  html += "<p>Network Connected: <span class=\"status\">" + String(SSID) + "</span></p>\n";
  html += "</div>\n";
  html += "</body>\n";
  html += "</html>\n";
  return html;
  ;
}
String on() {
  return "<a href=\"/on\">Turn ON</a>";
}

void handleRoute()
{
  server.send(200, "text/html", page());
}
void handleOn()
{
  server.send(200,"text/html",on());
  digitalWrite(ledPin, HIGH);
  server.sendHeader("Location", "/");
  server.send(303);
}
// put function declarations here:
// int myFunction(int, int);
const int ledPin = 2;
const char *SSID = "ANITAB LAB";
const char *PASSWORD = "@Akirachix2011";

void setup()
{
  // put your setup code here, to run once:
  // int result = myFunction(2, 3);
  //pinMode(ledPin, OUTPUT);
  Serial.begin(115200);
  Serial.println("readdyyy");
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASSWORD);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.print("....");
  }
  Serial.print(SSID);
  server.begin();

  server.on("/", handleRoute);
  server.on("/on", handleOn);

  Serial.println(WiFi.localIP());

  Serial.printf("connecting");
}

void loop()
{

  server.handleClient();
}