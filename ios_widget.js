// --- CONFIGURATION ---
// Replace with your ESP8266 IP Address
const esp_ip = "192.168.1.XX"; 
const url = `http://${esp_ip}/gas`;

let widget = await createWidget();

if (config.runsInWidget) {
  Script.setWidget(widget);
} else {
  widget.presentSmall();
}
Script.complete();

async function createWidget() {
  let w = new ListWidget();
  w.backgroundColor = new Color("#1a1a1a");

  let gasValue = "---";
  let statusColor = new Color("#555555");
  let statusText = "Loading";

  try {
    let req = new Request(url);
    req.timeoutInterval = 3; 
    let response = await req.loadString();
    let val = parseInt(response);
    
    if (!isNaN(val)) {
      gasValue = val.toString();
      if (val < 200) {
        statusColor = new Color("#2ecc71"); // Green
        statusText = "Fresh Air";
      } else if (val < 450) {
        statusColor = new Color("#f1c40f"); // Yellow
        statusText = "Stale";
      } else {
        statusColor = new Color("#e74c3c"); // Red
        statusText = "Hazardous!";
      }
    }
  } catch (e) {
    statusText = "Offline";
  }

  let title = w.addText("AIR QUALITY");
  title.textColor = new Color("#aaaaaa");
  title.font = Font.systemFont(10);
  
  w.addSpacer(8);

  let valueText = w.addText(gasValue);
  valueText.textColor = statusColor;
  valueText.font = Font.boldSystemFont(36);
  
  w.addSpacer(4);
  
  let msg = w.addText(statusText);
  msg.textColor = statusColor;
  msg.font = Font.mediumSystemFont(12);

  return w;
}