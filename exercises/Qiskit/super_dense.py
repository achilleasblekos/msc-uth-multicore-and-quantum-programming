from qiskit import *
n = 2
qr = QuantumRegister(n, 'q')
cr = ClassicalRegister(n,'bit')
qc = QuantumCircuit(qr ,cr)
# προετοιμασία κυκλώματος
qc.h(0)
qc.cx(0,1)
qc.barrier()
msg = input("Μήνυμα (00,01,10,11)")

# Κωδικοποίηση
if msg == "00":
    ic.i(0)    # Μην κάνεις τπτ
elif msg == "10":
    qc.x(0) #  εφαρμογή μίας X πύλης
elif msg == "01":
    qc.z(0) # εφαρμογή μίας Ζ πύλης
elif msg == "11":
    qc.z(0) #  εφαρμογή μίας Ζ πύλης και στην συνέχεια μίας Χ πύλης
    qc.x(0) 
else:
  print("Μη αποδεκτό μήνυμα")
  

qc.barrier()
# Αποκωδικοποίηση και μέτρηση
qc.cx(0,1)
qc.h(0)
qc.barrier()
qc.measure(qr,cr)
qc.draw('mpl')

# Εμφάνιση αποτελέσματος
from qiskit.tools.visualization import plot_histogram
simulator = Aer.get_backend('qasm_simulator')
result = execute(qc, backend = simulator, counts=1024).result()
plot_histogram(result.get_counts(qc))
