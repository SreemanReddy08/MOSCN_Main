# FCFS Scheduling with Idle Time Handling

processes = [
    ["P1", 2, 4],
    ["P2", 1, 3],
    ["P3", 0, 1],
    ["P4", 3, 2]
]

# Sort by Arrival Time
processes.sort(key=lambda x: x[1])

ct = []  # Completion Time
tat = [] # Turnaround Time
wt = []  # Waiting Time

current_time = 0

for p in processes:
    pname, at, bt = p
    
    # CPU idle handling
    if current_time < at:
        current_time = at
    
    current_time += bt
    ct.append(current_time)
    tat.append(current_time - at)
    wt.append((current_time - at) - bt)

# Print Result Table
print("Process\tAT\tBT\tCT\tTAT\tWT")
total_tat = 0
total_wt = 0

for i in range(len(processes)):
    pname, at, bt = processes[i]
    print(f"{pname}\t{at}\t{bt}\t{ct[i]}\t{tat[i]}\t{wt[i]}")
    total_tat += tat[i]
    total_wt += wt[i]

print("\nTotal TAT =", total_tat)
print("Total WT =", total_wt)
print("Average TAT =", total_tat / len(processes))
print("Average WT =", total_wt / len(processes))





# Non-Preemptive SJF Scheduling

processes = [
    ["P1", 0, 8],
    ["P2", 1, 4],
    ["P3", 2, 9],
    ["P4", 3, 5]
]

n = len(processes)
completed = 0
current_time = 0
visited = [False] * n

ct = [0] * n
tat = [0] * n
wt = [0] * n

while completed != n:
    idx = -1
    min_bt = float('inf')
    
    # Finding process with min burst among arrived ones
    for i in range(n):
        if processes[i][1] <= current_time and not visited[i]:
            if processes[i][2] < min_bt:
                min_bt = processes[i][2]
                idx = i

    # CPU Idle
    if idx == -1:
        current_time += 1
        continue
    
    # Process found — execute it
    current_time += processes[idx][2]  # Add BT
    ct[idx] = current_time
    tat[idx] = ct[idx] - processes[idx][1]
    wt[idx] = tat[idx] - processes[idx][2]
    
    visited[idx] = True
    completed += 1

# Print table
print("Process\tAT\tBT\tCT\tTAT\tWT")
total_tat = total_wt = 0

for i in range(n):
    pname, at, bt = processes[i]
    print(f"{pname}\t{at}\t{bt}\t{ct[i]}\t{tat[i]}\t{wt[i]}")
    total_tat += tat[i]
    total_wt += wt[i]

print("\nAverage TAT =", total_tat / n)
print("Average WT =", total_wt / n)
