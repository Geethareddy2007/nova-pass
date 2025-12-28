# Nova Band - OLED Display Message System

A Flask-based web application for managing messages that scroll on an OLED display connected to an ESP32 microcontroller. The system includes user authentication, message management, and API endpoints for ESP32 communication.

## Features

- 🔐 **User Authentication**: Secure login/registration system
- 📱 **Message Management**: Create, view, and delete messages with priority levels
- 🖥️ **Modern UI**: Beautiful Tailwind CSS interface with dark theme
- 🔌 **ESP32 API**: RESTful endpoints for OLED display communication
- 📊 **Priority System**: Normal, High, and Urgent message priorities
- 🗄️ **Database Storage**: SQLite database for persistent message storage

## Project Structure

```
nova-band/
├── app.py                 # Main Flask application
├── requirements.txt       # Python dependencies
├── README.md             # This file
├── templates/            # HTML templates
│   ├── base.html         # Base template with navigation
│   ├── login.html        # Login page
│   ├── register.html     # Registration page
│   └── index.html        # Main dashboard
└── static/              # Static assets
    ├── css/             # CSS files (Tailwind CDN used)
    └── js/              # JavaScript files
        └── main.js      # Main JavaScript functionality
```

## Installation

1. **Clone or download the project**
   ```bash
   cd /path/to/your/project
   ```

2. **Create a virtual environment (recommended)**
   ```bash
   python -m venv venv
   source venv/bin/activate  # On Windows: venv\Scripts\activate
   ```

3. **Install dependencies**
   ```bash
   pip install -r requirements.txt
   ```

4. **Run the application**
   ```bash
   python app.py
   ```

5. **Access the web interface**
   - Open your browser and go to `http://localhost:5000`
   - Default admin credentials: `admin` / `admin123`

## Usage

### Web Interface

1. **Login/Register**: Create an account or use the default admin account
2. **Send Messages**: Use the dashboard to create messages with different priority levels
3. **Manage Messages**: View, delete, and organize your messages
4. **Monitor Activity**: Track message creation and user activity

### ESP32 Integration

The application provides RESTful API endpoints for ESP32 communication:

#### Get All Messages
```http
GET /api/messages
```

**Response:**
```json
[
  {
    "id": 1,
    "content": "Hello from Nova Band!",
    "author": "admin",
    "created_at": "2024-01-01T12:00:00",
    "priority": 2
  }
]
```

#### Get Specific Message
```http
GET /api/messages/{id}
```

**Response:**
```json
{
  "id": 1,
  "content": "Hello from Nova Band!",
  "author": "admin",
  "created_at": "2024-01-01T12:00:00",
  "priority": 2
}
```

### ESP32 Arduino Code Example

```cpp
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* serverURL = "http://YOUR_SERVER_IP:5000/api/messages";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  
  Serial.println("Connected to WiFi");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    fetchAndDisplayMessages();
    delay(30000); // Check every 30 seconds
  }
}

void fetchAndDisplayMessages() {
  HTTPClient http;
  http.begin(serverURL);
  
  int httpCode = http.GET();
  
  if (httpCode > 0) {
    String payload = http.getString();
    Serial.println("Received messages:");
    Serial.println(payload);
    
    // Parse JSON and display on OLED
    displayMessagesOnOLED(payload);
  } else {
    Serial.println("Error on HTTP request");
  }
  
  http.end();
}

void displayMessagesOnOLED(String jsonData) {
  // Parse JSON and implement OLED scrolling logic
  // This depends on your specific OLED library (SSD1306, etc.)
  DynamicJsonDocument doc(1024);
  deserializeJson(doc, jsonData);
  
  JsonArray messages = doc.as<JsonArray>();
  
  for (JsonObject message : messages) {
    String content = message["content"];
    int priority = message["priority"];
    
    // Display message on OLED with scrolling
    // Implementation depends on your OLED library
    Serial.println("Message: " + content + " (Priority: " + String(priority) + ")");
  }
}
```

## Configuration

### Environment Variables

You can customize the application by setting these environment variables:

- `SECRET_KEY`: Flask secret key for sessions (default: auto-generated)
- `DATABASE_URL`: Database connection string (default: SQLite)
- `FLASK_ENV`: Set to 'production' for production deployment

### Database

The application uses SQLite by default, which creates a `nova_band.db` file in the project directory. For production, consider using PostgreSQL or MySQL.

## Security Notes

- Change the default admin password immediately
- Use environment variables for sensitive configuration
- Implement HTTPS in production
- Consider rate limiting for API endpoints
- Validate and sanitize all user inputs

## Deployment

### Local Development
```bash
python app.py
```

### Production Deployment

1. **Using Gunicorn**:
   ```bash
   pip install gunicorn
   gunicorn -w 4 -b 0.0.0.0:5000 app:app
   ```

2. **Using Docker**:
   ```dockerfile
   FROM python:3.9-slim
   WORKDIR /app
   COPY requirements.txt .
   RUN pip install -r requirements.txt
   COPY . .
   EXPOSE 5000
   CMD ["gunicorn", "-w", "4", "-b", "0.0.0.0:5000", "app:app"]
   ```

## API Documentation

### Authentication Endpoints

- `POST /login` - User login
- `POST /register` - User registration
- `GET /logout` - User logout

### Message Endpoints

- `POST /send_message` - Create new message
- `GET /delete_message/{id}` - Delete message (soft delete)
- `GET /api/messages` - Get all active messages (API)
- `GET /api/messages/{id}` - Get specific message (API)

## Troubleshooting

### Common Issues

1. **Port already in use**: Change the port in `app.py` or kill the process using port 5000
2. **Database errors**: Delete `nova_band.db` to reset the database
3. **ESP32 connection issues**: Check WiFi credentials and server IP address
4. **Permission errors**: Ensure proper file permissions for the database file

### Logs

The application logs important events to the console. Check the terminal output for debugging information.

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test thoroughly
5. Submit a pull request

## License

This project is open source. Feel free to modify and distribute according to your needs.

## Support

For issues and questions:
- Check the troubleshooting section
- Review the ESP32 integration examples
- Ensure all dependencies are properly installed
- Verify network connectivity for ESP32 communication

---

**Nova Band** - Bringing messages to life on OLED displays! 🚀
