# fetch_weather.py
# Saves formatted weather data to weather.txt for C to read
import json, urllib.request

try:
    # Example using NWS API for Wilmington, NC coordinates (34.2257, -77.9447)
    url = "https://api.weather.gov/stations/KILM/observations/latest"
    req = urllib.request.Request(url, headers={'User-Agent': 'RaylibArt/1.0'})
    with urllib.request.urlopen(req) as response:
        data = json.loads(response.read().decode())
        properties = data['properties']
        
        # Convert C to F
        temp_c = properties['temperature']['value'] or 28.8
        temp_f = (temp_c * 9/5) + 32
        
        # Wind speed in mph
        wind_kmh = properties['windSpeed']['value'] or 8.0
        wind_mph = wind_kmh * 0.621371
        
        humidity = properties['relativeHumidity']['value'] or 76.0

    with open("weather.txt", "w") as f:
        f.write(f"{temp_f:.1f},{wind_mph:.1f},{humidity:.1f}\n")
    print("Fetched latest weather successfully.")
except Exception as e:
    # Fallback to current defaults if network request fails
    with open("weather.txt", "w") as f:
        f.write("84.0,5.0,76.0\n")
    print(f"Using default weather data (Error: {e})")