from flask import *
import pymysql
import pyqrcode
import cv2
import threading

flag1=0
dat=""
aadhar=""

try:
    print("DB Conecting...")
    con=pymysql.connect(host="localhost",user="root",passwd="root",port=3306,db="ev_charging",charset="utf8")
    cmd=con.cursor()
    print("DB Connected!")
except Exception as e:
    print(e)

app=Flask(__name__)

@app.route('/check', methods=['GET', 'POST'])
def check():
    global flag1,dat
    val = request.get_data().decode()
    print(val)
    if val == "A":
        val = ""
        flag1=1
    
    result = "None"
    if dat:
        result = dat
        dat=""
    return result

@app.route('/test', methods=['GET', 'POST'])
def test():
    global aadhar,dat
    val = request.get_data().decode()
    print(val)
    if val:
        dat = "CHARGED"
        cmd.execute("SELECT * FROM accounts WHERE aadhar = %s", (aadhar,))
        valss = cmd.fetchone()
        print(valss)
        balance = int(valss[2])
        if balance < 100:
            ret="No Balance"
        else:
            new_balance = balance - 100
            cmd.execute("UPDATE accounts SET balance = %s WHERE aadhar = %s", (
                new_balance, aadhar))
            con.commit()
            ret="Done"
    return ret

@app.route('/login',methods=['POST'])
def login():
        uname=request.form['username']
        password=request.form['password']
        cmd.execute("select * from login where username='"+uname+"' and password='"+password+"'")
        s = cmd.fetchone()
        print(s)
        if s:
            print(s[0])
            print(s[3])
            return jsonify({'status': 'ok','lid':s[0],'type':s[3]})
        else:
            return jsonify({'status': 'error'})

@app.route('/register',methods=['POST'])
def register():
    try:
        aadhar=request.form['aadhar']
        name=request.form['cust_name']
        address = request.form['address']
        post=request.form['post']
        pin=request.form['pin']
        email = request.form['email']
        phone = request.form['phone']

        cmd.execute("insert into login values(null,'" + email + "','" + phone + "','user')")
        id=con.insert_id()
        s = str(aadhar) + ',' + str(name)
        url = pyqrcode.create(s)
        fname = str(id) + '.jpg'
        url.png("C://Users//computer//PycharmProjects//EV_charging//src//static//QR_codes/" + fname,scale=8)
        cmd.execute("insert into customer_register values("+str(id)+",'"+aadhar+"','"+name+"','"+address+"','"+post+"','"+pin+"','"+email+"','"+phone+"','"+fname+"')")
        cmd.execute("insert into accounts values("+str(id)+",'"+str(aadhar)+"','1000')")

        con.commit()


        return jsonify({'status':'ok'})
    except Exception as e:
        print(str(e))
        return jsonify({'status': 'error'})

@app.route('/view_customers',methods=['GET'])
def view_customers():
    cmd.execute("select * from customer_register")
    row_headers = [x[0] for x in cmd.description]
    s = cmd.fetchall()
    print(s)
    json_data = []
    for result in s:
        json_data.append(dict(zip(row_headers, result)))
    con.commit()
    return jsonify(json_data)
@app.route('/add_money',methods=['POST'])
def add_money():
    try:
        id=request.form['id']
        amount=request.form['amount']
        cmd.execute("select balance from accounts where id="+str(id)+"")
        s=cmd.fetchone()
        balance=int(s[0])+int(amount)
        print(str(balance))
        cmd.execute("update accounts set balance='"+str(balance)+"' where id="+id+"")
        con.commit()

        return jsonify({'status': 'ok'})
    except:
        return jsonify({'status': 'error'})

@app.route('/view_balance',methods=['GET','POST'])
def view_balance():
    id=request.form['lid']
    cmd.execute("select * from accounts where id="+str(id)+"")
    row_headers = [x[0] for x in cmd.description]
    s = cmd.fetchall()
    print(s)
    json_data = []
    for result in s:
        json_data.append(dict(zip(row_headers, result)))
    con.commit()
    return jsonify(json_data)
@app.route('/view_code',methods=['POST'])
def view_code():
    try:
        id = request.form['lid']
        cmd.execute("select fname from customer_register where id="+str(id)+"")
        v=cmd.fetchone()
        print(v[0])

        return jsonify({'img': v[0]})
    except Exception as e:
        print(e)
        return jsonify({'img': 'error'})
    

def main():
    global flag1
    threading.Thread(target=connect).start()
    while True:
        if flag1==1:
            flag1=0
            scan_qr_code()

    
def scan_qr_code():
    global dat,flag1,aadhar
    cap = cv2.VideoCapture(0)
    detector = cv2.QRCodeDetector()

    while True:
        ret, img = cap.read()
        data, bbox, _ = detector.detectAndDecode(img)

        if bbox is not None:
            bbox = bbox[0].astype(int)
            for i in range(len(bbox)):
                cv2.line(img, tuple(bbox[i]), tuple(bbox[(i + 1) % len(bbox)]), color=(255, 0, 0), thickness=2)
            if data:
                con=pymysql.connect(host="localhost",user="root",passwd="root",port=3306,db="ev_charging",charset="utf8")
                cmd=con.cursor()
                dr=data.split(",")
                print(dr)
                print(data)
                aadhar=dr[0]
                name = dr[1].strip(" '\"")
                print(aadhar)
                print(name)
                cmd.execute("SELECT * FROM customer_register WHERE aadhar = %s", (aadhar,))
                valss = cmd.fetchone()
                print("Account =",valss)
                if valss:
                    print("Account exists")
                    dat="SCANNED"
                    flag1=0
                    break
                else:
                    print("Account does not exist")
                    
        cv2.imshow("QR Code Scanner", img)
        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    cap.release()
    cv2.destroyAllWindows()

def connect():
    app.run(host="0.0.0.0",port=5000)

if __name__=="__main__":
    main()
