import { Button, Render, Text, View } from "lvgljs-ui";
import React, { useState } from "react";

function App() {
  const [buttonText, setButtonText] = useState("Hello");

  return (
    <View style={{ "background-color": "blue" }}>
      <Button style={{ "background-color": "red" }} onPressed={() => {
        setButtonText("Button pressed");
      }}>
        <Text>{buttonText}</Text>
      </Button>
    </View>
  );
}

Render.render(<App />);
