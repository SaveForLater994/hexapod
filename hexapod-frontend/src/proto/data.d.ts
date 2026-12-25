import * as $protobuf from "protobufjs";
import Long = require("long");

/** Namespace robot. */
export namespace robot {

    /** Namespace data. */
    namespace data {

        /**
         * Properties of a Vector.
         * @deprecated Use robot.data.Vector.$Properties instead.
         */
        interface IVector extends robot.data.Vector.$Properties {
        }

        /** Represents a Vector. */
        class Vector {

            /**
             * Constructs a new Vector.
             * @param [properties] Properties to set
             */
            constructor(properties?: robot.data.Vector.$Properties);

            /** Unknown fields preserved while decoding when enabled */
            $unknowns?: Uint8Array[];

            /** Vector X. */
            X: number;

            /** Vector Y. */
            Y: number;

            /** Vector Z. */
            Z: number;

            /**
             * Creates a new Vector instance using the specified properties.
             * @param [properties] Properties to set
             * @returns Vector instance
             */
            static create(properties: robot.data.Vector.$Shape): robot.data.Vector & robot.data.Vector.$Shape;
            static create(properties?: robot.data.Vector.$Properties): robot.data.Vector;

            /**
             * Encodes the specified Vector message. Does not implicitly {@link robot.data.Vector.verify|verify} messages.
             * @param message Vector message or plain object to encode
             * @param [writer] Writer to encode to
             * @returns Writer
             */
            static encode(message: robot.data.Vector.$Properties, writer?: $protobuf.Writer): $protobuf.Writer;

            /**
             * Encodes the specified Vector message, length delimited. Does not implicitly {@link robot.data.Vector.verify|verify} messages.
             * @param message Vector message or plain object to encode
             * @param [writer] Writer to encode to
             * @returns Writer
             */
            static encodeDelimited(message: robot.data.Vector.$Properties, writer?: $protobuf.Writer): $protobuf.Writer;

            /**
             * Decodes a Vector message from the specified reader or buffer.
             * @param reader Reader or buffer to decode from
             * @param [length] Message length if known beforehand
             * @returns {robot.data.Vector & robot.data.Vector.$Shape} Vector
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            static decode(reader: ($protobuf.Reader|Uint8Array), length?: number): robot.data.Vector & robot.data.Vector.$Shape;

            /**
             * Decodes a Vector message from the specified reader or buffer, length delimited.
             * @param reader Reader or buffer to decode from
             * @returns {robot.data.Vector & robot.data.Vector.$Shape} Vector
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            static decodeDelimited(reader: ($protobuf.Reader|Uint8Array)): robot.data.Vector & robot.data.Vector.$Shape;

            /**
             * Verifies a Vector message.
             * @param message Plain object to verify
             * @returns `null` if valid, otherwise the reason why it is not
             */
            static verify(message: { [k: string]: any }): (string|null);

            /**
             * Creates a Vector message from a plain object. Also converts values to their respective internal types.
             * @param object Plain object
             * @returns Vector
             */
            static fromObject(object: { [k: string]: any }): robot.data.Vector;

            /**
             * Creates a plain object from a Vector message. Also converts values to other types if specified.
             * @param message Vector
             * @param [options] Conversion options
             * @returns Plain object
             */
            static toObject(message: robot.data.Vector, options?: $protobuf.IConversionOptions): { [k: string]: any };

            /**
             * Converts this Vector to JSON.
             * @returns JSON object
             */
            toJSON(): { [k: string]: any };

            /**
             * Gets the type url for Vector
             * @param [prefix] Custom type url prefix, defaults to `"type.googleapis.com"`
             * @returns The type url
             */
            static getTypeUrl(prefix?: string): string;
        }

        namespace Vector {

            /** Properties of a Vector. */
            interface $Properties {

                /** Vector X */
                X?: (number|null);

                /** Vector Y */
                Y?: (number|null);

                /** Vector Z */
                Z?: (number|null);

                /** Unknown fields preserved while decoding when enabled */
                $unknowns?: Uint8Array[];
            }

            /** Shape of a Vector. */
            type $Shape = robot.data.Vector.$Properties;
        }

        /**
         * Properties of a LegData.
         * @deprecated Use robot.data.LegData.$Properties instead.
         */
        interface ILegData extends robot.data.LegData.$Properties {
        }

        /** Represents a LegData. */
        class LegData {

            /**
             * Constructs a new LegData.
             * @param [properties] Properties to set
             */
            constructor(properties?: robot.data.LegData.$Properties);

            /** Unknown fields preserved while decoding when enabled */
            $unknowns?: Uint8Array[];

            /** LegData coxaAngle. */
            coxaAngle: number;

            /** LegData femurAngle. */
            femurAngle: number;

            /** LegData tibiaAngle. */
            tibiaAngle: number;

            /** LegData isWorking. */
            isWorking: boolean;

            /**
             * Creates a new LegData instance using the specified properties.
             * @param [properties] Properties to set
             * @returns LegData instance
             */
            static create(properties: robot.data.LegData.$Shape): robot.data.LegData & robot.data.LegData.$Shape;
            static create(properties?: robot.data.LegData.$Properties): robot.data.LegData;

            /**
             * Encodes the specified LegData message. Does not implicitly {@link robot.data.LegData.verify|verify} messages.
             * @param message LegData message or plain object to encode
             * @param [writer] Writer to encode to
             * @returns Writer
             */
            static encode(message: robot.data.LegData.$Properties, writer?: $protobuf.Writer): $protobuf.Writer;

            /**
             * Encodes the specified LegData message, length delimited. Does not implicitly {@link robot.data.LegData.verify|verify} messages.
             * @param message LegData message or plain object to encode
             * @param [writer] Writer to encode to
             * @returns Writer
             */
            static encodeDelimited(message: robot.data.LegData.$Properties, writer?: $protobuf.Writer): $protobuf.Writer;

            /**
             * Decodes a LegData message from the specified reader or buffer.
             * @param reader Reader or buffer to decode from
             * @param [length] Message length if known beforehand
             * @returns {robot.data.LegData & robot.data.LegData.$Shape} LegData
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            static decode(reader: ($protobuf.Reader|Uint8Array), length?: number): robot.data.LegData & robot.data.LegData.$Shape;

            /**
             * Decodes a LegData message from the specified reader or buffer, length delimited.
             * @param reader Reader or buffer to decode from
             * @returns {robot.data.LegData & robot.data.LegData.$Shape} LegData
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            static decodeDelimited(reader: ($protobuf.Reader|Uint8Array)): robot.data.LegData & robot.data.LegData.$Shape;

            /**
             * Verifies a LegData message.
             * @param message Plain object to verify
             * @returns `null` if valid, otherwise the reason why it is not
             */
            static verify(message: { [k: string]: any }): (string|null);

            /**
             * Creates a LegData message from a plain object. Also converts values to their respective internal types.
             * @param object Plain object
             * @returns LegData
             */
            static fromObject(object: { [k: string]: any }): robot.data.LegData;

            /**
             * Creates a plain object from a LegData message. Also converts values to other types if specified.
             * @param message LegData
             * @param [options] Conversion options
             * @returns Plain object
             */
            static toObject(message: robot.data.LegData, options?: $protobuf.IConversionOptions): { [k: string]: any };

            /**
             * Converts this LegData to JSON.
             * @returns JSON object
             */
            toJSON(): { [k: string]: any };

            /**
             * Gets the type url for LegData
             * @param [prefix] Custom type url prefix, defaults to `"type.googleapis.com"`
             * @returns The type url
             */
            static getTypeUrl(prefix?: string): string;
        }

        namespace LegData {

            /** Properties of a LegData. */
            interface $Properties {

                /** LegData coxaAngle */
                coxaAngle?: (number|null);

                /** LegData femurAngle */
                femurAngle?: (number|null);

                /** LegData tibiaAngle */
                tibiaAngle?: (number|null);

                /** LegData isWorking */
                isWorking?: (boolean|null);

                /** Unknown fields preserved while decoding when enabled */
                $unknowns?: Uint8Array[];
            }

            /** Shape of a LegData. */
            type $Shape = robot.data.LegData.$Properties;
        }

        /**
         * Properties of a Joystick.
         * @deprecated Use robot.data.Joystick.$Properties instead.
         */
        interface IJoystick extends robot.data.Joystick.$Properties {
        }

        /** Represents a Joystick. */
        class Joystick {

            /**
             * Constructs a new Joystick.
             * @param [properties] Properties to set
             */
            constructor(properties?: robot.data.Joystick.$Properties);

            /** Unknown fields preserved while decoding when enabled */
            $unknowns?: Uint8Array[];

            /** Joystick position. */
            position?: (robot.data.Vector.$Properties|null);

            /** Joystick yaw. */
            yaw: number;

            /**
             * Creates a new Joystick instance using the specified properties.
             * @param [properties] Properties to set
             * @returns Joystick instance
             */
            static create(properties: robot.data.Joystick.$Shape): robot.data.Joystick & robot.data.Joystick.$Shape;
            static create(properties?: robot.data.Joystick.$Properties): robot.data.Joystick;

            /**
             * Encodes the specified Joystick message. Does not implicitly {@link robot.data.Joystick.verify|verify} messages.
             * @param message Joystick message or plain object to encode
             * @param [writer] Writer to encode to
             * @returns Writer
             */
            static encode(message: robot.data.Joystick.$Properties, writer?: $protobuf.Writer): $protobuf.Writer;

            /**
             * Encodes the specified Joystick message, length delimited. Does not implicitly {@link robot.data.Joystick.verify|verify} messages.
             * @param message Joystick message or plain object to encode
             * @param [writer] Writer to encode to
             * @returns Writer
             */
            static encodeDelimited(message: robot.data.Joystick.$Properties, writer?: $protobuf.Writer): $protobuf.Writer;

            /**
             * Decodes a Joystick message from the specified reader or buffer.
             * @param reader Reader or buffer to decode from
             * @param [length] Message length if known beforehand
             * @returns {robot.data.Joystick & robot.data.Joystick.$Shape} Joystick
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            static decode(reader: ($protobuf.Reader|Uint8Array), length?: number): robot.data.Joystick & robot.data.Joystick.$Shape;

            /**
             * Decodes a Joystick message from the specified reader or buffer, length delimited.
             * @param reader Reader or buffer to decode from
             * @returns {robot.data.Joystick & robot.data.Joystick.$Shape} Joystick
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            static decodeDelimited(reader: ($protobuf.Reader|Uint8Array)): robot.data.Joystick & robot.data.Joystick.$Shape;

            /**
             * Verifies a Joystick message.
             * @param message Plain object to verify
             * @returns `null` if valid, otherwise the reason why it is not
             */
            static verify(message: { [k: string]: any }): (string|null);

            /**
             * Creates a Joystick message from a plain object. Also converts values to their respective internal types.
             * @param object Plain object
             * @returns Joystick
             */
            static fromObject(object: { [k: string]: any }): robot.data.Joystick;

            /**
             * Creates a plain object from a Joystick message. Also converts values to other types if specified.
             * @param message Joystick
             * @param [options] Conversion options
             * @returns Plain object
             */
            static toObject(message: robot.data.Joystick, options?: $protobuf.IConversionOptions): { [k: string]: any };

            /**
             * Converts this Joystick to JSON.
             * @returns JSON object
             */
            toJSON(): { [k: string]: any };

            /**
             * Gets the type url for Joystick
             * @param [prefix] Custom type url prefix, defaults to `"type.googleapis.com"`
             * @returns The type url
             */
            static getTypeUrl(prefix?: string): string;
        }

        namespace Joystick {

            /** Properties of a Joystick. */
            interface $Properties {

                /** Joystick position */
                position?: (robot.data.Vector.$Properties|null);

                /** Joystick yaw */
                yaw?: (number|null);

                /** Unknown fields preserved while decoding when enabled */
                $unknowns?: Uint8Array[];
            }

            /** Shape of a Joystick. */
            type $Shape = robot.data.Joystick.$Properties;
        }

        /**
         * Properties of a Telemetry.
         * @deprecated Use robot.data.Telemetry.$Properties instead.
         */
        interface ITelemetry extends robot.data.Telemetry.$Properties {
        }

        /** Represents a Telemetry. */
        class Telemetry {

            /**
             * Constructs a new Telemetry.
             * @param [properties] Properties to set
             */
            constructor(properties?: robot.data.Telemetry.$Properties);

            /** Unknown fields preserved while decoding when enabled */
            $unknowns?: Uint8Array[];

            /** Telemetry pitch. */
            pitch: number;

            /** Telemetry roll. */
            roll: number;

            /** Telemetry floorHeight. */
            floorHeight: number;

            /** Telemetry isPowered. */
            isPowered: boolean;

            /** Telemetry batteryPercentage. */
            batteryPercentage: number;

            /** Telemetry currentWalkMode. */
            currentWalkMode: number;

            /** Telemetry leftFront. */
            leftFront?: (robot.data.LegData.$Properties|null);

            /** Telemetry leftMiddle. */
            leftMiddle?: (robot.data.LegData.$Properties|null);

            /** Telemetry leftBack. */
            leftBack?: (robot.data.LegData.$Properties|null);

            /** Telemetry rightFront. */
            rightFront?: (robot.data.LegData.$Properties|null);

            /** Telemetry rightMiddle. */
            rightMiddle?: (robot.data.LegData.$Properties|null);

            /** Telemetry rightBack. */
            rightBack?: (robot.data.LegData.$Properties|null);

            /**
             * Creates a new Telemetry instance using the specified properties.
             * @param [properties] Properties to set
             * @returns Telemetry instance
             */
            static create(properties: robot.data.Telemetry.$Shape): robot.data.Telemetry & robot.data.Telemetry.$Shape;
            static create(properties?: robot.data.Telemetry.$Properties): robot.data.Telemetry;

            /**
             * Encodes the specified Telemetry message. Does not implicitly {@link robot.data.Telemetry.verify|verify} messages.
             * @param message Telemetry message or plain object to encode
             * @param [writer] Writer to encode to
             * @returns Writer
             */
            static encode(message: robot.data.Telemetry.$Properties, writer?: $protobuf.Writer): $protobuf.Writer;

            /**
             * Encodes the specified Telemetry message, length delimited. Does not implicitly {@link robot.data.Telemetry.verify|verify} messages.
             * @param message Telemetry message or plain object to encode
             * @param [writer] Writer to encode to
             * @returns Writer
             */
            static encodeDelimited(message: robot.data.Telemetry.$Properties, writer?: $protobuf.Writer): $protobuf.Writer;

            /**
             * Decodes a Telemetry message from the specified reader or buffer.
             * @param reader Reader or buffer to decode from
             * @param [length] Message length if known beforehand
             * @returns {robot.data.Telemetry & robot.data.Telemetry.$Shape} Telemetry
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            static decode(reader: ($protobuf.Reader|Uint8Array), length?: number): robot.data.Telemetry & robot.data.Telemetry.$Shape;

            /**
             * Decodes a Telemetry message from the specified reader or buffer, length delimited.
             * @param reader Reader or buffer to decode from
             * @returns {robot.data.Telemetry & robot.data.Telemetry.$Shape} Telemetry
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            static decodeDelimited(reader: ($protobuf.Reader|Uint8Array)): robot.data.Telemetry & robot.data.Telemetry.$Shape;

            /**
             * Verifies a Telemetry message.
             * @param message Plain object to verify
             * @returns `null` if valid, otherwise the reason why it is not
             */
            static verify(message: { [k: string]: any }): (string|null);

            /**
             * Creates a Telemetry message from a plain object. Also converts values to their respective internal types.
             * @param object Plain object
             * @returns Telemetry
             */
            static fromObject(object: { [k: string]: any }): robot.data.Telemetry;

            /**
             * Creates a plain object from a Telemetry message. Also converts values to other types if specified.
             * @param message Telemetry
             * @param [options] Conversion options
             * @returns Plain object
             */
            static toObject(message: robot.data.Telemetry, options?: $protobuf.IConversionOptions): { [k: string]: any };

            /**
             * Converts this Telemetry to JSON.
             * @returns JSON object
             */
            toJSON(): { [k: string]: any };

            /**
             * Gets the type url for Telemetry
             * @param [prefix] Custom type url prefix, defaults to `"type.googleapis.com"`
             * @returns The type url
             */
            static getTypeUrl(prefix?: string): string;
        }

        namespace Telemetry {

            /** Properties of a Telemetry. */
            interface $Properties {

                /** Telemetry pitch */
                pitch?: (number|null);

                /** Telemetry roll */
                roll?: (number|null);

                /** Telemetry floorHeight */
                floorHeight?: (number|null);

                /** Telemetry isPowered */
                isPowered?: (boolean|null);

                /** Telemetry batteryPercentage */
                batteryPercentage?: (number|null);

                /** Telemetry currentWalkMode */
                currentWalkMode?: (number|null);

                /** Telemetry leftFront */
                leftFront?: (robot.data.LegData.$Properties|null);

                /** Telemetry leftMiddle */
                leftMiddle?: (robot.data.LegData.$Properties|null);

                /** Telemetry leftBack */
                leftBack?: (robot.data.LegData.$Properties|null);

                /** Telemetry rightFront */
                rightFront?: (robot.data.LegData.$Properties|null);

                /** Telemetry rightMiddle */
                rightMiddle?: (robot.data.LegData.$Properties|null);

                /** Telemetry rightBack */
                rightBack?: (robot.data.LegData.$Properties|null);

                /** Unknown fields preserved while decoding when enabled */
                $unknowns?: Uint8Array[];
            }

            /** Shape of a Telemetry. */
            type $Shape = robot.data.Telemetry.$Properties;
        }

        /**
         * Properties of an Alert.
         * @deprecated Use robot.data.Alert.$Properties instead.
         */
        interface IAlert extends robot.data.Alert.$Properties {
        }

        /** Represents an Alert. */
        class Alert {

            /**
             * Constructs a new Alert.
             * @param [properties] Properties to set
             */
            constructor(properties?: robot.data.Alert.$Properties);

            /** Unknown fields preserved while decoding when enabled */
            $unknowns?: Uint8Array[];

            /** Alert message. */
            message: string;

            /** Alert code. */
            code: number;

            /**
             * Creates a new Alert instance using the specified properties.
             * @param [properties] Properties to set
             * @returns Alert instance
             */
            static create(properties: robot.data.Alert.$Shape): robot.data.Alert & robot.data.Alert.$Shape;
            static create(properties?: robot.data.Alert.$Properties): robot.data.Alert;

            /**
             * Encodes the specified Alert message. Does not implicitly {@link robot.data.Alert.verify|verify} messages.
             * @param message Alert message or plain object to encode
             * @param [writer] Writer to encode to
             * @returns Writer
             */
            static encode(message: robot.data.Alert.$Properties, writer?: $protobuf.Writer): $protobuf.Writer;

            /**
             * Encodes the specified Alert message, length delimited. Does not implicitly {@link robot.data.Alert.verify|verify} messages.
             * @param message Alert message or plain object to encode
             * @param [writer] Writer to encode to
             * @returns Writer
             */
            static encodeDelimited(message: robot.data.Alert.$Properties, writer?: $protobuf.Writer): $protobuf.Writer;

            /**
             * Decodes an Alert message from the specified reader or buffer.
             * @param reader Reader or buffer to decode from
             * @param [length] Message length if known beforehand
             * @returns {robot.data.Alert & robot.data.Alert.$Shape} Alert
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            static decode(reader: ($protobuf.Reader|Uint8Array), length?: number): robot.data.Alert & robot.data.Alert.$Shape;

            /**
             * Decodes an Alert message from the specified reader or buffer, length delimited.
             * @param reader Reader or buffer to decode from
             * @returns {robot.data.Alert & robot.data.Alert.$Shape} Alert
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            static decodeDelimited(reader: ($protobuf.Reader|Uint8Array)): robot.data.Alert & robot.data.Alert.$Shape;

            /**
             * Verifies an Alert message.
             * @param message Plain object to verify
             * @returns `null` if valid, otherwise the reason why it is not
             */
            static verify(message: { [k: string]: any }): (string|null);

            /**
             * Creates an Alert message from a plain object. Also converts values to their respective internal types.
             * @param object Plain object
             * @returns Alert
             */
            static fromObject(object: { [k: string]: any }): robot.data.Alert;

            /**
             * Creates a plain object from an Alert message. Also converts values to other types if specified.
             * @param message Alert
             * @param [options] Conversion options
             * @returns Plain object
             */
            static toObject(message: robot.data.Alert, options?: $protobuf.IConversionOptions): { [k: string]: any };

            /**
             * Converts this Alert to JSON.
             * @returns JSON object
             */
            toJSON(): { [k: string]: any };

            /**
             * Gets the type url for Alert
             * @param [prefix] Custom type url prefix, defaults to `"type.googleapis.com"`
             * @returns The type url
             */
            static getTypeUrl(prefix?: string): string;
        }

        namespace Alert {

            /** Properties of an Alert. */
            interface $Properties {

                /** Alert message */
                message?: (string|null);

                /** Alert code */
                code?: (number|null);

                /** Unknown fields preserved while decoding when enabled */
                $unknowns?: Uint8Array[];
            }

            /** Shape of an Alert. */
            type $Shape = robot.data.Alert.$Properties;
        }

        /**
         * Properties of a ServerMessage.
         * @deprecated Use robot.data.ServerMessage.$Properties instead.
         */
        interface IServerMessage extends robot.data.ServerMessage.$Properties {
        }

        /** Represents a ServerMessage. */
        class ServerMessage {

            /**
             * Constructs a new ServerMessage.
             * @param [properties] Properties to set
             */
            constructor(properties?: robot.data.ServerMessage.$Properties);

            /** Unknown fields preserved while decoding when enabled */
            $unknowns?: Uint8Array[];

            /** ServerMessage telemetry. */
            telemetry?: (robot.data.Telemetry.$Properties|null);

            /** ServerMessage alert. */
            alert?: (robot.data.Alert.$Properties|null);

            /** ServerMessage payload. */
            payload?: ("telemetry"|"alert");

            /**
             * Creates a new ServerMessage instance using the specified properties.
             * @param [properties] Properties to set
             * @returns ServerMessage instance
             */
            static create(properties: robot.data.ServerMessage.$Shape): robot.data.ServerMessage & robot.data.ServerMessage.$Shape;
            static create(properties?: robot.data.ServerMessage.$Properties): robot.data.ServerMessage;

            /**
             * Encodes the specified ServerMessage message. Does not implicitly {@link robot.data.ServerMessage.verify|verify} messages.
             * @param message ServerMessage message or plain object to encode
             * @param [writer] Writer to encode to
             * @returns Writer
             */
            static encode(message: robot.data.ServerMessage.$Properties, writer?: $protobuf.Writer): $protobuf.Writer;

            /**
             * Encodes the specified ServerMessage message, length delimited. Does not implicitly {@link robot.data.ServerMessage.verify|verify} messages.
             * @param message ServerMessage message or plain object to encode
             * @param [writer] Writer to encode to
             * @returns Writer
             */
            static encodeDelimited(message: robot.data.ServerMessage.$Properties, writer?: $protobuf.Writer): $protobuf.Writer;

            /**
             * Decodes a ServerMessage message from the specified reader or buffer.
             * @param reader Reader or buffer to decode from
             * @param [length] Message length if known beforehand
             * @returns {robot.data.ServerMessage & robot.data.ServerMessage.$Shape} ServerMessage
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            static decode(reader: ($protobuf.Reader|Uint8Array), length?: number): robot.data.ServerMessage & robot.data.ServerMessage.$Shape;

            /**
             * Decodes a ServerMessage message from the specified reader or buffer, length delimited.
             * @param reader Reader or buffer to decode from
             * @returns {robot.data.ServerMessage & robot.data.ServerMessage.$Shape} ServerMessage
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            static decodeDelimited(reader: ($protobuf.Reader|Uint8Array)): robot.data.ServerMessage & robot.data.ServerMessage.$Shape;

            /**
             * Verifies a ServerMessage message.
             * @param message Plain object to verify
             * @returns `null` if valid, otherwise the reason why it is not
             */
            static verify(message: { [k: string]: any }): (string|null);

            /**
             * Creates a ServerMessage message from a plain object. Also converts values to their respective internal types.
             * @param object Plain object
             * @returns ServerMessage
             */
            static fromObject(object: { [k: string]: any }): robot.data.ServerMessage;

            /**
             * Creates a plain object from a ServerMessage message. Also converts values to other types if specified.
             * @param message ServerMessage
             * @param [options] Conversion options
             * @returns Plain object
             */
            static toObject(message: robot.data.ServerMessage, options?: $protobuf.IConversionOptions): { [k: string]: any };

            /**
             * Converts this ServerMessage to JSON.
             * @returns JSON object
             */
            toJSON(): { [k: string]: any };

            /**
             * Gets the type url for ServerMessage
             * @param [prefix] Custom type url prefix, defaults to `"type.googleapis.com"`
             * @returns The type url
             */
            static getTypeUrl(prefix?: string): string;
        }

        namespace ServerMessage {

            /** Properties of a ServerMessage. */
            interface $Properties {

                /** ServerMessage telemetry */
                telemetry?: (robot.data.Telemetry.$Properties|null);

                /** ServerMessage alert */
                alert?: (robot.data.Alert.$Properties|null);

                /** ServerMessage payload */
                payload?: ("telemetry"|"alert");

                /** Unknown fields preserved while decoding when enabled */
                $unknowns?: Uint8Array[];
            }

            /** Narrowed shape of a ServerMessage. */
            type $Shape = {
              telemetry?: robot.data.Telemetry.$Shape|null;
              alert?: robot.data.Alert.$Shape|null;
              $unknowns?: Uint8Array[];
            } & (
              ({ payload?: undefined; telemetry?: null; alert?: null }|{ payload?: "telemetry"; telemetry: robot.data.Telemetry.$Shape; alert?: null }|{ payload?: "alert"; telemetry?: null; alert: robot.data.Alert.$Shape })
            );
        }
    }
}
