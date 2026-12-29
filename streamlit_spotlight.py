# Python Streamlit Code for sending Serial commands over USB to Arduino Uno for rotating the TowerPro MG996R Servo and hence the spotlight with the user-specified sweep time (in minutes).
# Also, allows sending "M" command to Uno so that potentiometer control dominates over Automated Mode

import streamlit as st
import serial
import serial.tools.list_ports

# Page Configuration
st.set_page_config(page_title="Spot Light Positioning", page_icon="🔅", layout="centered")

# Main Heading
st.title("🔅 Spot Light Positioning")

# --- SERIAL CONNECTION SIDEBAR ---
st.sidebar.header("🔌 Arduino Connection")

# Detect available COM ports
ports = [port.device for port in serial.tools.list_ports.comports()]
selected_port = st.sidebar.selectbox("Select COM Port", ports if ports else ["No ports found"])
baud_rate = st.sidebar.number_input("Baud Rate", value=9600, step=100)

# Initialize session state for serial connection if not present
if "ser" not in st.session_state:
    st.session_state.ser = None

# Connect Button
if st.sidebar.button("Connect"):
    try:
        if st.session_state.ser and st.session_state.ser.is_open:
            st.session_state.ser.close()
        st.session_state.ser = serial.Serial(selected_port, baud_rate, timeout=1)
        st.sidebar.success(f"Successfully connected to {selected_port}")
    except Exception as e:
        st.sidebar.error(f"Connection failed: {e}")

# Disconnect Button
if st.sidebar.button("Disconnect"):
    if st.session_state.ser and st.session_state.ser.is_open:
        st.session_state.ser.close()
        st.session_state.ser = None
        st.sidebar.info("Disconnected from serial port.")

# --- TABS CREATION ---
tab1, tab2 = st.tabs(["Automated Tracking", "Manual Tracking"])

# --- TAB 1: AUTOMATED TRACKING ---
with tab1:
    st.subheader("Automated Tracking Control")

    # Initialize session state for tracking automate button click
    if "automate_clicked" not in st.session_state:
        st.session_state.automate_clicked = False

    # Automate Button
    if st.button("Automate"):
        st.session_state.automate_clicked = True
        if st.session_state.ser and st.session_state.ser.is_open:
            st.session_state.ser.write(b'A')
            st.success("Sent 'A' to Arduino.")
        else:
            st.warning("Warning: Serial port is not connected! Please connect via the sidebar.")

    # Show numeric input only after 'Automate' has been clicked
    if st.session_state.automate_clicked:
        st.markdown("---")
        # Numeric input restricted to integers only
        traversal_minutes = st.number_input(
            "Enter traversal time in minutes", 
            min_value=0, 
            step=1, 
            format="%d",
            key="traversal_input"
        )

        # Send button appears after clicking Automate and entering value
        if st.button("Send"):
            if st.session_state.ser and st.session_state.ser.is_open:
                # Format the integer value to send over serial (e.g., adding a newline)
                data_to_send = f"{int(traversal_minutes*60)}\n"
                st.session_state.ser.write(data_to_send.encode('utf-8'))
                st.success(f"Sent traversal time ({traversal_minutes} mins) to Arduino.")
            else:
                st.warning("Warning: Serial port is not connected!")

# --- TAB 2: MANUAL TRACKING ---
with tab2:
    st.subheader("Manual Tracking Control")

    # Manual Button
    if st.button("Manual"):
        if st.session_state.ser and st.session_state.ser.is_open:
            st.session_state.ser.write(b'M')
            st.success("Sent 'M' to Arduino.")
        else:
            st.warning("Warning: Serial port is not connected! Please connect via the sidebar.")
