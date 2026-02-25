import { useState } from 'react';

function Foo() {
    const [bar, setBar] = useState(0);

    console.log(bar);

    // Function to get a dynamic color based on the value of `bar`
    const getColor = () => {
        const colors = ["#4caf50", "#2196f3", "#ff5722", "#ffeb3b", "#9c27b0"];
        return colors[bar % colors.length]; // Cycle through colors
    };

    return (
        <div
            onClick={() => setBar(bar + 1)}
            style={{
                fontSize: "24px",
                textAlign: "center",
                padding: "20px",
                margin: "20px auto",
                width: "200px",
                borderRadius: "15px",
                cursor: "pointer",
                backgroundColor: getColor(),
                color: "#fff",
                boxShadow: "0px 4px 10px rgba(0, 0, 0, 0.2)",
                transition: "all 0.3s ease",
            }}
            onMouseOver={(e) => (e.target.style.transform = "scale(1.1)")}
            onMouseOut={(e) => (e.target.style.transform = "scale(1)")}
        >
            {bar}
        </div>
    );
}

export default Foo;
