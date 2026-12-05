#include <WiFi.h>
#include <WebServer.h>

// set up ESP32 WiFi Access Point
const char* apSSID = "ESP32-Chat";
const char* apPassword = "esp32chat";

WebServer server(80);

String lastMessage = "No messages yet";
String serialBuffer = "";

// set up website
void handleRoot() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <title>ESP32 Chat</title>
  </head>
  <body>
    <h1>ESP32 Chat</h1>

    <h3>Latest Message:</h3>
    <p id="message">Loading...</p>

    <form action="/send" method="GET">
      <input type="text" name="msg" placeholder="Type a message">
      <input type="submit" value="Send">
    </form>

    <script>
      setInterval(function() {
        fetch('/latest')
          .then(response => response.text())
          .then(message => {
            document.getElementById('message').textContent = message;
          });
      }, 500);
    </script>

  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

// set up communication from website to ESP32
void handleSend() {
  if (server.hasArg("msg")) {
    String websiteMessage = server.arg("msg"); // input message

    Serial.print("Website received: "); // check communication to ESP32
    Serial.println(websiteMessage);

    Serial2.println(websiteMessage); // Serial2 == serial monitor for Arduino

    Serial.println("Message sent to Arduino!"); // check communication from ESP32
  }

  server.sendHeader("Location", "/");
  server.send(303);
}

void handleLatest() {
  server.send(200, "text/plain", lastMessage);
}

// starts up both serial monitors, WiFi access point, and website
void setup() {
  Serial2.begin(9600, SERIAL_8N1, 16, 17);

  WiFi.mode(WIFI_AP);
  WiFi.setSleep(false);
  WiFi.softAP(apSSID, apPassword);

  Serial.begin(115200);

  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/send", handleSend);
  server.on("/latest", handleLatest);

  server.begin();
}

// continuously reads website for commands
void loop() {

  server.handleClient();

  while (Serial2.available()) {

    char c = Serial2.read();

    if (c == '\n') {

      serialBuffer.trim();

      if (serialBuffer.length() > 0) {
        lastMessage = serialBuffer;
        serialBuffer = "";
      }

    }
    else if (c != '\r') {
      serialBuffer += c;
    }
  }
}
