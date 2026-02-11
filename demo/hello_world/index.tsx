import { Button, Dimensions, Render, Text, View } from "lvgljs-ui";
import React, { useState } from "react";

const { width, height } = Dimensions.window

const style = {
  window: {
    height: height,
    width: width,
    padding: '16px',
    'border-radius': 0,
    'border-width': 0,
    'background-color': '#FFF'
  },
  button: {
    'background-color': '#FF0000',
    width: '90px',
  }
}

function App() {
  const [buttonText, setButtonText] = useState("Hello");

  return (
    <View style={style.window}>
      <Button style={style.button} onPressed={() => {
        setButtonText("clicked");
      }}>
        <Text>{buttonText}</Text>
      </Button>
    </View>
  );
}

Render.render(<App />);
