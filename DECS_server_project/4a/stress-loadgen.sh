#!/bin/bash

if [ "$#" -ne 3 ]; then
    echo "Usage: $0 <number_of_clients> <server_ip> <server_port>"
    exit 1
fi

NUM_CLIENTS=$1
SERVER_IP=$2
SERVER_PORT=$3

# Compile the client program
gcc stress-client.c -o stress-client

if [ $? -ne 0 ]; then
    echo "Compilation of client.c failed"
    exit 1
fi

echo "Starting $NUM_CLIENTS clients to connect to $SERVER_IP:$SERVER_PORT"

start_time=$(date +%s)  # Record the start time

# Start all clients
for ((i = 1; i <= $NUM_CLIENTS; i++)); do
    ./stress-client $SERVER_IP $SERVER_PORT $i &
done

# Wait for all clients to finish
wait

end_time=$(date +%s)  # Record the end time
duration=$(( end_time - start_time ))

echo "All clients have finished. Total duration: $duration seconds"
