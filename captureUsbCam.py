import cv2
import requests
import serial 


contImg = 0
url = "http://10.10.60.38:8000/index.json"
SERIAL_PORT = '/dev/ttyACM1'
SERIAL_BAUDRATE = 115200
# initialize the camera
def writeSerial(data,sp):
        
        sp.write(data)
        
def readSerial(sp):
        return sp.readline().replace("\n", "")

def InviaComando(data):
        sp = serial.Serial(SERIAL_PORT, SERIAL_BAUDRATE, timeout=1) 
        
        
        writeSerial(data.encode(),sp)
                
       
        
        #print ("writing to serial: " + data)
 
        # look for incoming serial data
        if (sp.inWaiting() > 0):
            data = readSerial(sp)
            #print ("reading from serial: " + data)




while(True):
    cam = cv2.VideoCapture(0)
    ret, image = cam.read()

    if ret:
        
        if((contImg%15)==0):
            cv2.imwrite('/home/pi/www/image1.jpg',image)
##            r = requests.get(url)
##            j= r.json()
##
##            for p in j : 
##                tipo = p['name_object']
##                print(tipo)
##                if(tipo =="persona"):
##                    print("per")
##                    InviaComando("per")
##                else:
##                    print("obj")
##                    InviaComando("obj")
        contImg=contImg+1
    cam.release()
    



    
    
    


    
    