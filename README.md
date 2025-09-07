Steps to execute:
- Bring up the 3 servers in lab
- Connect to servers and find the public ip address of each server `ip addr show`
- Run the below command to open the required ports for connection
```bash
# On server 1
sudo firewall-cmd --permanent --add-port=5001/tcp
sudo firewall-cmd --reload

# On server 2
sudo firewall-cmd --permanent --add-port=5002/tcp
sudo firewall-cmd --reload
```
- Copy the files on respective machines, server1.c on Server 1 (master) etc
- Modify the `SERVER2_IP` in server1.c with your Server 2 IP
- Modify the `SERVER1_IP` in client.c with your Server 1 IP
- Create the files for testing on server 1 and server 2 e.g. to simulate replication
```
# Run on both servers
mkdir /home/cloud/Desktop/server_files
echo "Same file content" >> /home/cloud/Desktop/server_files/same.txt

# Run on Server 1
echo "Server1 different file content" >> /home/cloud/Desktop/server_files/different.txt
echo "Only exists on Server 1" >> /home/cloud/Desktop/server_files/unique.txt

# Run on Server 2
echo "Server2 different file content" >> /home/cloud/Desktop/server_files/different.txt
```

# TODO: Acutally setup the replication e.g.
```bash
# On server 1
rsync -avz /home/cloud/Desktop/server_files/ \
    cloud@172.31.122.106:/home/cloud/Desktop/server_files/
```

- Compile the files on all servers
```
# On Server 1
gcc server1.c -o server1 # Compile

# On Server 2
gcc server2.c -o server2 # Compile

# On Server 1
./server1

# On Server 2
./server2

# On Client
gcc client.c -o client
./client
```

- Provide the file path on client prompt e.g. `/home/cloud/Desktop/server_files/same.txt`
